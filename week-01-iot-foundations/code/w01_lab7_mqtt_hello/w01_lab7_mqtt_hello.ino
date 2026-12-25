// Lab 1.7 - Talk with MQTT (publish / subscribe)
//
// The board sends a message every 10 seconds.
// You can turn its LED on and off from your phone.
//
// Library: "PubSubClient" by Nick O'Leary
// Wiring : GPIO 15 -> 220 ohm resistor -> LED (+), LED (-) -> GND
//
// WARNING: broker.hivemq.com is a public test broker.
// Everybody can read your messages. Never send private data to it.

#include <WiFi.h>
#include <PubSubClient.h>
#include "secrets.h"

const char *BROKER = "broker.hivemq.com";
const int LED_PIN = 15;

WiFiClient net;
PubSubClient mqtt(net);

String deviceId;        // a different name for every board
String dataTopic;       // we publish here
String ledTopic;        // we listen here
unsigned long lastSend = 0;
unsigned long lastTry = 0;

// This function runs when a message arrives.
void onMessage(char *topic, byte *payload, unsigned int length) {
  String text;
  for (unsigned int i = 0; i < length; i++) {
    text += (char)payload[i];
  }
  Serial.println("Message on " + String(topic) + ": " + text);

  if (text == "on")  digitalWrite(LED_PIN, HIGH);
  if (text == "off") digitalWrite(LED_PIN, LOW);
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_NAME, WIFI_PASSWORD);
  Serial.print("Connecting to Wi-Fi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println(" connected");

  deviceId = "bdiot-" + String((uint32_t)(ESP.getEfuseMac() >> 16), HEX);
  dataTopic = "bdiot/" + deviceId + "/data";
  ledTopic = "bdiot/" + deviceId + "/led";
  Serial.println("Subscribe to this topic on your phone: " + dataTopic);
  Serial.println("Send on or off to this topic:          " + ledTopic);

  mqtt.setServer(BROKER, 1883);
  mqtt.setCallback(onMessage);
}

void loop() {
  if (!mqtt.connected()) {
    if (lastTry == 0 || millis() - lastTry >= 3000) {   // try every 3 seconds
      lastTry = millis();
      Serial.print("Connecting to MQTT broker... ");
      if (mqtt.connect(deviceId.c_str())) {
        Serial.println("OK");
        mqtt.subscribe(ledTopic.c_str());
      } else {
        Serial.println("failed, code " + String(mqtt.state()));
      }
    }
    return;
  }

  mqtt.loop();                          // keep the connection alive

  if (lastSend == 0 || millis() - lastSend >= 10000) {
    lastSend = millis();
    String message = "{\"uptime\":" + String(millis() / 1000) +
                     ",\"wifi_signal\":" + String(WiFi.RSSI()) + "}";
    mqtt.publish(dataTopic.c_str(), message.c_str());
    Serial.println("Sent: " + message);
  }
}
