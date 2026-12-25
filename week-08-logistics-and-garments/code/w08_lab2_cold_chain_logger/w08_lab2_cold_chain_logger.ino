// Lab 8.2 - Cold chain logger. It never loses data.
//
// Every reading goes to flash memory first. Then it goes to the server.
// The board deletes a message only when the server says "I have it" (QoS 1).
//
// Test: stop the server for 5 minutes. Start it again.
//       The graph must have no hole.
//
// Libraries: "ArduinoMqttClient" by Arduino, "ArduinoJson",
//            "DallasTemperature" and "OneWire"
// Wiring   : DS18B20 red -> 3V3, black -> GND, yellow -> GPIO 6
//            4.7k resistor between GPIO 6 and 3V3
//            buzzer (+) -> GPIO 42, buzzer (-) -> GND
// No sensor at home? Write PRACTICE = true.

#include <WiFi.h>
#include <ArduinoMqttClient.h>
#include <ArduinoJson.h>
#include <OneWire.h>
#include <DallasTemperature.h>
#include "secrets.h"
#include "cold_alarm.h"
#include "offline_queue.h"

const char *SITE = "coldstore1";
const char *DEVICE = "room01";
const int SENSOR_PIN = 6;
const int BUZZER_PIN = 42;
const unsigned long READ_TIME = 10000;   // demo: 10 s. Real life: 60 s.
const bool PRACTICE = false;             // true = make a practice value. In a real room always false!

OneWire oneWire(SENSOR_PIN);
DallasTemperature sensors(&oneWire);
WiFiClient net;
MqttClient mqtt(net);
OfflineQueue queue;
ColdAlarm coldAlarm;

String topic = String("iot/") + SITE + "/" + DEVICE + "/history";
unsigned long lastRead = 0;
unsigned long lastTry = 0;

bool clockIsReady() { return time(nullptr) > 1700000000; }

// Returns NAN ("no number") when the sensor does not work. Never hide a fault!
float readTemperature() {
  if (PRACTICE) return 4.0 + random(-10, 11) / 10.0;
  for (int tries = 0; tries < 3; tries++) {        // one bad reading is normal: try again
    sensors.requestTemperatures();
    float value = sensors.getTempCByIndex(0);
    if (value > -60 && value < 80) return value;   // -127 = no contact, 85 = no measurement
  }
  return NAN;
}

void saveReading() {
  float temperature = readTemperature();
  bool sensorOk = !isnan(temperature);
  bool alarm = coldAlarm.update(millis(), temperature);
  digitalWrite(BUZZER_PIN, alarm ? HIGH : LOW);
  if (!sensorOk) Serial.println("SENSOR FAULT. Check the wires. (No sensor at home? Write PRACTICE = true)");

  if (!clockIsReady()) {
    // Without the real time, the data is useless. A real product has a clock
    // chip with a battery (DS3231).
    Serial.println("Waiting for the clock...");
    return;
  }

  JsonDocument doc;
  doc["ts"] = (long)time(nullptr);
  if (sensorOk) doc["temperature"] = round(temperature * 100) / 100.0;
  doc["sensor_ok"] = sensorOk ? 1 : 0;
  doc["alarm"] = alarm ? 1 : 0;
  String text;
  serializeJson(doc, text);

  bool saved = queue.push(text);
  Serial.printf("%s %s  waiting: %d\n", saved ? "Saved" : "MEMORY FULL", text.c_str(), queue.waiting());
}

// Returns true only when the broker answers "I have it".
bool sendOne(const String &text) {
  mqtt.beginMessage(topic, (unsigned long)text.length(), false, 1);   // QoS 1
  mqtt.print(text);
  return mqtt.endMessage() == 1;
}

void keepConnected() {
  if (WiFi.status() != WL_CONNECTED || mqtt.connected()) return;
  if (lastTry != 0 && millis() - lastTry < 5000) return;
  lastTry = millis();

  Serial.print("Connecting to MQTT... ");
  if (mqtt.connect(MQTT_HOST, MQTT_PORT)) {
    Serial.println("OK");
  } else {
    Serial.printf("failed, code %d\n", mqtt.connectError());
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(BUZZER_PIN, OUTPUT);
  sensors.begin();

  if (!queue.begin()) Serial.println("Flash memory problem!");
  Serial.printf("Messages from before the restart: %d\n", queue.waiting());

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_NAME, WIFI_PASSWORD);
  configTime(0, 0, "pool.ntp.org", "time.google.com");   // UTC time for the server

  mqtt.setId(String(SITE) + "-" + DEVICE);
  mqtt.setUsernamePassword(MQTT_USER, MQTT_PASSWORD);
  mqtt.setConnectionTimeout(5000);
}

void loop() {
  if (lastRead == 0 || millis() - lastRead >= READ_TIME) {
    lastRead = millis();
    saveReading();
  }

  keepConnected();
  if (mqtt.connected()) {
    mqtt.poll();
    int sent = queue.sendOld(10, sendOne);       // 10 at a time, then back to work
    if (sent > 0) Serial.printf("Server has %d more. Waiting: %d\n", sent, queue.waiting());
  }
}
