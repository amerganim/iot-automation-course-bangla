// Lab 1.6 - Send data to the cloud with HTTPS (request / response)
//
// Before you start:
//   1) Make a free account at thingspeak.com and create a channel.
//      Turn on Field 1 (temperature) and Field 2 (humidity).
//   2) Copy secrets.example.h to secrets.h and fill it in.
// Needs ESP32 core 3.3.13 or newer.

#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include "secrets.h"

const unsigned long SEND_TIME = 20000;   // free ThingSpeak needs 15 s or more
unsigned long lastSend = 0;

// Practice values. Later, put your real sensor code from Lab 1.5 here.
float readTemperature() { return 28.0 + random(0, 50) / 10.0; }
float readHumidity()    { return 60.0 + random(0, 100) / 10.0; }

void connectWiFi() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_NAME, WIFI_PASSWORD);
  Serial.print("Connecting to Wi-Fi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.print(" connected. My IP address: ");
  Serial.println(WiFi.localIP());
}

// HTTPS checks the date of the server certificate. So we need the real time.
void setClock() {
  configTime(6 * 3600, 0, "pool.ntp.org", "time.google.com");  // Bangladesh = UTC+6
  Serial.print("Getting the time");
  while (time(nullptr) < 1700000000) {
    delay(500);
    Serial.print(".");
  }
  Serial.println(" OK");
}

void sendToCloud(float temperature, float humidity) {
  WiFiClientSecure client;
  client.useBuiltinCACertBundle();       // check that the server is real

  HTTPClient http;
  http.begin(client, "https://api.thingspeak.com/update");
  http.addHeader("Content-Type", "application/x-www-form-urlencoded");

  String body = "api_key=" THINGSPEAK_WRITE_KEY;
  body += "&field1=" + String(temperature, 1);
  body += "&field2=" + String(humidity, 1);

  int code = http.POST(body);            // send the request, wait for the answer
  String answer = http.getString();
  http.end();

  Serial.print("HTTP code: ");
  Serial.print(code);                    // 200 = OK
  Serial.print("   Entry number: ");
  Serial.println(answer);                // 0 = ThingSpeak did not save it
}

void setup() {
  Serial.begin(115200);
  delay(500);
  connectWiFi();
  setClock();
}

void loop() {
  if (WiFi.status() != WL_CONNECTED) {
    connectWiFi();
  }

  if (lastSend == 0 || millis() - lastSend >= SEND_TIME) {
    lastSend = millis();
    sendToCloud(readTemperature(), readHumidity());
  }
}
