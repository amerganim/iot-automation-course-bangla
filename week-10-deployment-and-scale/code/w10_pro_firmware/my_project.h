// CHANGE ONLY THIS FILE FOR A NEW PROJECT.
// All other files stay the same for every customer.
#pragma once
#include <ArduinoJson.h>

const int RELAY_PIN = 41;                   // never GPIO 40: it is HIGH at every start

// Many relay modules turn on with LOW. Then change these two lines.
const int RELAY_ON = HIGH;
const int RELAY_OFF = LOW;

// 1) Runs one time at the start.
void startProject() {
  // Safe start: output first, then OFF at once. The ESP32 ignores digitalWrite before pinMode.
  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, RELAY_OFF);
}

// 2) Runs 10 times per second, also when there is no internet.
//    Put your control rules and your safety rules here.
//    Keep it fast. Never use a long delay here.
void runControl() {
}

// 3) Put your measurements in the message.
void readValues(JsonDocument &message) {
  message["temperature"] = 28.0 + random(0, 50) / 10.0;     // practice value
  message["relay1"] = digitalRead(RELAY_PIN) == RELAY_ON ? 1 : 0;
}

// 4) An order from the dashboard. Example: {"relay1": 1}
void handleCommand(JsonDocument &command) {
  if (command["relay1"].is<int>()) {
    digitalWrite(RELAY_PIN, command["relay1"].as<int>() == 1 ? RELAY_ON : RELAY_OFF);
  }
}
