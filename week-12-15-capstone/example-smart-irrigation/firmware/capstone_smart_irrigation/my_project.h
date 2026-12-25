// Smart irrigation controller. All project code is in this file.
//
// Wiring:
//   soil sensor AOUT -> GPIO 4        tank float switch -> GPIO 47 and GND
//   flow meter (YF-S201) -> GPIO 7    pump relay -> GPIO 41
//   setup button -> GPIO 6 and GND    status LED -> GPIO 15
// The YF-S201 gives 5 V pulses. Three resistors: yellow wire -> 10k -> GPIO 7,
// 20k from GPIO 7 to GND, 4.7k between the yellow and the red wire.
#pragma once
#include <ArduinoJson.h>
#include <Preferences.h>
#include "irrigation_logic.h"
#include "flow_logic.h"
#include "orders.h"

const int SOIL_PIN = 4;
const int FLOW_PIN = 7;
const int PUMP_PIN = 41;                 // never GPIO 40: it is HIGH at every start
const int TANK_PIN = 47;
const float PULSES_PER_LITER = 450.0;    // check it with a 10 liter bucket

// Many relay modules turn on with LOW. Then change these two lines.
const int PUMP_ON = HIGH;
const int PUMP_OFF = LOW;

IrrigationController controller;
FlowGuard flowGuard;
Orders orders;
Preferences fieldBox;

int dryMv = 2600, wetMv = 1100;          // start values. Calibrate your own sensor!
int soilMv = 0;                          // what the sensor says now
float soil = 0;                          // percent
bool sensorOk = false;
bool tankHasWater = false;
uint32_t lastControl = 0;
volatile uint32_t flowPulses = 0;
bool savedLock = false, savedNoFlow = false, savedAuto = true;   // the same values as in flash

void IRAM_ATTR countFlow() { flowPulses = flowPulses + 1; }

// 1) Runs one time at the start.
void startProject() {
  // Safe start: output first, then OFF at once. The ESP32 ignores digitalWrite before pinMode.
  pinMode(PUMP_PIN, OUTPUT);
  digitalWrite(PUMP_PIN, PUMP_OFF);
  pinMode(TANK_PIN, INPUT_PULLUP);
  pinMode(FLOW_PIN, INPUT);
  attachInterrupt(digitalPinToInterrupt(FLOW_PIN), countFlow, RISING);

  fieldBox.begin("field", false);
  dryMv = fieldBox.getInt("dry", dryMv);
  wetMv = fieldBox.getInt("wet", wetMv);
  controller.settings.startBelow = fieldBox.getFloat("startBelow", 35);
  controller.settings.stopAbove = fieldBox.getFloat("stopAbove", 60);

  // A power cut must not delete a lock. A person must check the pump first.
  savedLock = fieldBox.getBool("locked", false);
  savedNoFlow = fieldBox.getBool("noFlow", false);
  savedAuto = fieldBox.getBool("auto", true);
  if (savedLock) controller.lock();
  flowGuard.fault = savedNoFlow;
  orders.autoMode = savedAuto;
}

// Writes to flash only when the value is new. Flash memory does not like many writes.
void remember(const char *name, bool value, bool &saved) {
  if (value == saved) return;
  saved = value;
  fieldBox.putBool(name, value);
}

// 2) Runs 10 times per second, also when there is no internet.
void runControl() {
  uint32_t now = millis();
  if (now - lastControl < 1000) return;  // one time per second is enough for soil
  lastControl = now;

  long sum = 0;
  for (int i = 0; i < 32; i++) sum += analogReadMilliVolts(SOIL_PIN);
  soilMv = sum / 32;
  sensorOk = soilMv > wetMv - 500 && soilMv < dryMv + 400;
  soil = constrain(100.0f * (dryMv - soilMv) / (dryMv - wetMv), 0.0f, 100.0f);
  tankHasWater = digitalRead(TANK_PIN) == LOW;

  bool noWater = flowGuard.update(now, controller.pumpOn, flowPulses);
  bool pump = controller.update(now, orders.soilForRules(now, soil), sensorOk, tankHasWater && !noWater);
  digitalWrite(PUMP_PIN, pump ? PUMP_ON : PUMP_OFF);

  remember("locked", controller.isLocked(), savedLock);
  remember("noFlow", flowGuard.fault, savedNoFlow);
  remember("auto", orders.autoMode, savedAuto);
}

// 3) Measurements for the server.
void readValues(JsonDocument &message) {
  message["soil"] = round(soil * 10) / 10.0;
  message["soil_mv"] = soilMv;                         // you need it for the calibration
  message["pump"] = controller.pumpOn ? 1 : 0;
  message["liters"] = round(flowPulses / PULSES_PER_LITER * 10) / 10.0;
  message["tank_ok"] = tankHasWater ? 1 : 0;
  message["sensor_ok"] = sensorOk ? 1 : 0;
  message["flow_fault"] = flowGuard.fault ? 1 : 0;
  message["reason"] = (int)controller.reason;          // number from irrigation_logic.h
}

// 4) Orders from the dashboard. Examples:
//    {"water_minutes": 5}          water now for 5 minutes (1 to 10). 0 = stop now
//    {"skip_hours": 12}            rain is coming: do not start for 12 hours
//    {"auto": 0}                   automatic mode off
//    {"start_below": 30, "stop_above": 55}
//    {"calibrate": "dry"}          the sensor is in dry soil now
//    {"calibrate": "wet"}          the sensor is in wet soil now
//    {"unlock": 1}                 a person checked the pump
void handleCommand(JsonDocument &command) {
  if (command["water_minutes"].is<int>()) {
    int minutes = constrain(command["water_minutes"].as<int>(), 0, 10);
    orders.waterNow(millis(), minutes * 60000UL);
  }
  if (command["skip_hours"].is<int>()) {
    int hours = constrain(command["skip_hours"].as<int>(), 0, 72);
    orders.skip(millis(), hours * 3600000UL);
  }
  if (command["auto"].is<int>()) orders.autoMode = command["auto"].as<int>() == 1;

  float start = command["start_below"] | controller.settings.startBelow;
  float stop = command["stop_above"] | controller.settings.stopAbove;
  if (start >= 5 && stop <= 95 && stop - start >= 10) {      // refuse strange numbers
    controller.settings.startBelow = start;
    controller.settings.stopAbove = stop;
    fieldBox.putFloat("startBelow", start);
    fieldBox.putFloat("stopAbove", stop);
  }
  const char *point = command["calibrate"] | "";
  if (strcmp(point, "dry") == 0 && soilMv > wetMv + 200) {   // dry and wet must be different
    dryMv = soilMv;
    fieldBox.putInt("dry", dryMv);
  }
  if (strcmp(point, "wet") == 0 && soilMv < dryMv - 200) {
    wetMv = soilMv;
    fieldBox.putInt("wet", wetMv);
  }
  if (command["unlock"].is<int>() && command["unlock"].as<int>() == 1) {
    controller.unlock();
    flowGuard.clear();
  }
}
