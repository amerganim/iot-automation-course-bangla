// Smart irrigation controller. All project code is in this file.
//
// Wiring:
//   soil sensor AOUT -> GPIO 4        tank float switch -> GPIO 47 and GND
//   flow meter (YF-S201) -> GPIO 7    pump relay -> GPIO 40
//   setup button -> GPIO 6 and GND    status LED -> GPIO 15
// The YF-S201 gives 5 V pulses. Use two resistors: 10k in series, 20k to GND.
#pragma once
#include <ArduinoJson.h>
#include <Preferences.h>
#include "irrigation_logic.h"
#include "flow_logic.h"

const int SOIL_PIN = 4;
const int FLOW_PIN = 7;
const int PUMP_PIN = 40;
const int TANK_PIN = 47;
const float PULSES_PER_LITER = 450.0;    // check it with a 10 liter bucket

// Many relay modules turn on with LOW. Then change these two lines.
const int PUMP_ON = HIGH;
const int PUMP_OFF = LOW;

IrrigationController controller;
FlowGuard flowGuard;
Preferences fieldBox;

int dryMv = 2600, wetMv = 1100;          // calibration (Lab 6.1)
float soil = 0;                          // percent
bool sensorOk = false;
bool tankHasWater = false;
bool autoMode = true;
uint32_t manualStart = 0, manualMs = 0;  // "water now" from the dashboard
uint32_t skipStart = 0, skipMs = 0;      // "rain is coming, wait" from the server
uint32_t lastControl = 0;
volatile uint32_t flowPulses = 0;

void IRAM_ATTR countFlow() { flowPulses = flowPulses + 1; }

// 1) Runs one time at the start.
void startProject() {
  digitalWrite(PUMP_PIN, PUMP_OFF);      // the pump is OFF before everything else
  pinMode(PUMP_PIN, OUTPUT);
  pinMode(TANK_PIN, INPUT_PULLUP);
  pinMode(FLOW_PIN, INPUT);
  attachInterrupt(digitalPinToInterrupt(FLOW_PIN), countFlow, RISING);

  fieldBox.begin("field", false);
  dryMv = fieldBox.getInt("dry", dryMv);
  wetMv = fieldBox.getInt("wet", wetMv);
  controller.settings.startBelow = fieldBox.getFloat("startBelow", 35);
  controller.settings.stopAbove = fieldBox.getFloat("stopAbove", 60);
}

// 2) Runs 10 times per second, also when there is no internet.
void runControl() {
  uint32_t now = millis();
  if (now - lastControl < 1000) return;  // one time per second is enough for soil
  lastControl = now;

  long sum = 0;
  for (int i = 0; i < 32; i++) sum += analogReadMilliVolts(SOIL_PIN);
  int mv = sum / 32;
  sensorOk = mv > wetMv - 500 && mv < dryMv + 400;
  soil = constrain(100.0f * (dryMv - mv) / (dryMv - wetMv), 0.0f, 100.0f);
  tankHasWater = digitalRead(TANK_PIN) == LOW;

  if (manualMs > 0 && now - manualStart >= manualMs) manualMs = 0;
  if (skipMs > 0 && now - skipStart >= skipMs) skipMs = 0;

  // The safety rules are always the same. We change only the soil value.
  float soilForLogic = soil;
  if (!autoMode || skipMs > 0) soilForLogic = 100;     // "wet": do not start
  if (manualMs > 0) soilForLogic = 0;                  // "dry": please start

  bool noWater = flowGuard.update(now, controller.pumpOn, flowPulses);
  bool pump = controller.update(now, soilForLogic, sensorOk, tankHasWater && !noWater);
  digitalWrite(PUMP_PIN, pump ? PUMP_ON : PUMP_OFF);
}

// 3) Measurements for the server.
void readValues(JsonDocument &message) {
  message["soil"] = round(soil * 10) / 10.0;
  message["pump"] = controller.pumpOn ? 1 : 0;
  message["liters"] = round(flowPulses / PULSES_PER_LITER * 10) / 10.0;
  message["tank_ok"] = tankHasWater ? 1 : 0;
  message["sensor_ok"] = sensorOk ? 1 : 0;
  message["flow_fault"] = flowGuard.fault ? 1 : 0;
  message["reason"] = (int)controller.reason;          // number from irrigation_logic.h
}

// 4) Orders from the dashboard. Examples:
//    {"water_minutes": 5}          water now for 5 minutes (safety rules stay on)
//    {"skip_hours": 12}            rain is coming: do not start for 12 hours
//    {"auto": 0}                   automatic mode off
//    {"start_below": 30, "stop_above": 55}
//    {"unlock": 1}                 a person checked the pump
void handleCommand(JsonDocument &command) {
  if (command["water_minutes"].is<int>()) {
    int minutes = constrain(command["water_minutes"].as<int>(), 0, 60);
    manualStart = millis();
    manualMs = minutes * 60000UL;
  }
  if (command["skip_hours"].is<int>()) {
    int hours = constrain(command["skip_hours"].as<int>(), 0, 72);
    skipStart = millis();
    skipMs = hours * 3600000UL;
  }
  if (command["auto"].is<int>()) autoMode = command["auto"].as<int>() == 1;

  float start = command["start_below"] | controller.settings.startBelow;
  float stop = command["stop_above"] | controller.settings.stopAbove;
  if (start >= 5 && stop <= 95 && stop - start >= 10) {      // refuse strange numbers
    controller.settings.startBelow = start;
    controller.settings.stopAbove = stop;
    fieldBox.putFloat("startBelow", start);
    fieldBox.putFloat("stopAbove", stop);
  }
  if (command["unlock"].is<int>() && command["unlock"].as<int>() == 1) {
    controller.unlock();
    flowGuard.clear();
  }
}
