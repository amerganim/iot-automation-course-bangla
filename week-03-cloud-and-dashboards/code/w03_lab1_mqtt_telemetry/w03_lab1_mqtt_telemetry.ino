// Lab 3.1 - Professional MQTT messages
//
// What is new here:
//   - a clear topic plan:  iot / <site> / <device> / <type>
//   - JSON messages
//   - "online" and "offline" status (Last Will)
//   - commands from the dashboard to a relay
//
// Libraries: "PubSubClient" by Nick O'Leary, "ArduinoJson" by Benoit Blanchon
// Wiring   : relay module IN -> GPIO 40 (or an LED with a 220 ohm resistor)

#include <WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>
#include "secrets.h"

const char *SITE = "farm1";
const char *DEVICE = "node01";
const int RELAY_PIN = 40;
const unsigned long SEND_TIME = 10000;

// Many relay modules turn on with LOW. Then change these two lines.
const int RELAY_ON = HIGH;
const int RELAY_OFF = LOW;

WiFiClient net;
PubSubClient mqtt(net);

String base = String("iot/") + SITE + "/" + DEVICE;
String telemetryTopic = base + "/telemetry";   // measurements
String statusTopic = base + "/status";         // online or offline
String stateTopic = base + "/state";           // is the relay on?
String commandTopic = base + "/cmd";           // orders from the dashboard

unsigned long lastSend = 0;
unsigned long lastTry = 0;

// Practice values. Later, use your real sensors.
float readTemperature() { return 28.0 + random(0, 60) / 10.0; }
float readHumidity()    { return 60.0 + random(0, 200) / 10.0; }

void sendState() {
  JsonDocument doc;
  doc["relay1"] = digitalRead(RELAY_PIN) == RELAY_ON ? 1 : 0;
  String text;
  serializeJson(doc, text);
  mqtt.publish(stateTopic.c_str(), text.c_str(), true);   // true = retained
}

// Example command:  {"relay1": 1}
void onMessage(char *topic, byte *payload, unsigned int length) {
  JsonDocument doc;
  DeserializationError error = deserializeJson(doc, payload, length);
  if (error) {
    Serial.println("Bad command. It is not JSON.");
    return;
  }
  if (doc["relay1"].is<int>()) {
    int wanted = doc["relay1"];
    digitalWrite(RELAY_PIN, wanted == 1 ? RELAY_ON : RELAY_OFF);
    Serial.printf("Relay 1 is now %s\n", wanted == 1 ? "ON" : "OFF");
    sendState();                        // tell the dashboard what really happened
  }
}

void sendTelemetry() {
  JsonDocument doc;
  doc["temperature"] = readTemperature();
  doc["humidity"] = readHumidity();
  doc["rssi"] = WiFi.RSSI();
  doc["uptime"] = millis() / 1000;

  String text;
  serializeJson(doc, text);
  bool ok = mqtt.publish(telemetryTopic.c_str(), text.c_str());
  Serial.println((ok ? "Sent: " : "NOT sent: ") + text);
}

void connectMqtt() {
  if (lastTry != 0 && millis() - lastTry < 3000) return;
  lastTry = millis();

  Serial.print("Connecting to MQTT... ");
  String clientId = String(SITE) + "-" + DEVICE;

  // Last Will: if this board dies, the broker says "offline" for it.
  bool ok = mqtt.connect(clientId.c_str(), MQTT_USER, MQTT_PASSWORD,
                         statusTopic.c_str(), 1, true, "offline");
  if (ok) {
    Serial.println("OK");
    mqtt.publish(statusTopic.c_str(), "online", true);
    mqtt.subscribe(commandTopic.c_str(), 1);
    sendState();
  } else {
    Serial.printf("failed, code %d\n", mqtt.state());
  }
}

void setup() {
  // Safe start: output first, then OFF at once. The ESP32 ignores digitalWrite before pinMode.
  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, RELAY_OFF);
  Serial.begin(115200);

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_NAME, WIFI_PASSWORD);
  mqtt.setServer(MQTT_HOST, MQTT_PORT);
  mqtt.setCallback(onMessage);
  mqtt.setBufferSize(512);              // the default 256 is small for JSON
}

void loop() {
  if (WiFi.status() != WL_CONNECTED) return;   // Wi-Fi reconnects by itself

  if (!mqtt.connected()) {
    connectMqtt();
    return;
  }
  mqtt.loop();

  if (millis() - lastSend >= SEND_TIME) {
    lastSend = millis();
    sendTelemetry();
  }
}
