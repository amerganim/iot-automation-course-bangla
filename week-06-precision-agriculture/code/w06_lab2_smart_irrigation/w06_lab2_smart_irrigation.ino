// Lab 6.2 - Smart irrigation with safety rules
//
// Dry soil  -> pump ON.   Wet soil -> pump OFF.
// Safety: empty tank, broken sensor and long run always stop the pump.
//
// Wiring:
//   soil sensor AOUT -> GPIO 4   (practice: a 10k potentiometer)
//   tank float switch between GPIO 47 and GND (closed = water is there)
//   relay module IN -> GPIO 41   (practice: an LED with a 220 ohm resistor)
//   unlock button between GPIO 6 and GND
//
// Safety: in this lab use a small 5 V or 12 V DC pump. Not 220 V.

#include "irrigation_logic.h"

const int SOIL_PIN = 4;
const int TANK_PIN = 47;
const int PUMP_PIN = 41;
const int BUTTON_PIN = 6;

const int DRY_MV = 2600;                 // write your numbers from Lab 6.1
const int WET_MV = 1100;

// Many relay modules turn on with LOW. Then change these two lines.
const int PUMP_ON = HIGH;
const int PUMP_OFF = LOW;

IrrigationController controller;
unsigned long lastRead = 0;
bool lastPump = false;
bool lastButton = false;

int readMilliVolts() {
  long sum = 0;
  for (int i = 0; i < 32; i++) sum += analogReadMilliVolts(SOIL_PIN);
  return sum / 32;
}

void setup() {
  // Safe start: output first, then OFF at once. The ESP32 ignores digitalWrite before pinMode.
  pinMode(PUMP_PIN, OUTPUT);
  digitalWrite(PUMP_PIN, PUMP_OFF);
  Serial.begin(115200);
  pinMode(TANK_PIN, INPUT_PULLUP);
  pinMode(BUTTON_PIN, INPUT_PULLUP);

  // Short times for the lab. Delete these two lines for a real field.
  controller.settings.maxRunMs = 20000;  // 20 seconds
  controller.settings.restMs = 10000;    // 10 seconds
}

void loop() {
  // Only a new press counts. A stuck button must not unlock again and again.
  bool button = digitalRead(BUTTON_PIN) == LOW;
  if (button && !lastButton) controller.unlock();
  lastButton = button;

  if (millis() - lastRead < 1000) return;
  lastRead = millis();

  int mv = readMilliVolts();
  // Far outside the normal range = broken wire or broken sensor
  bool sensorOk = mv > WET_MV - 500 && mv < DRY_MV + 400;
  float soil = constrain(100.0f * (DRY_MV - mv) / (DRY_MV - WET_MV), 0.0f, 100.0f);
  bool tankHasWater = digitalRead(TANK_PIN) == LOW;

  bool pump = controller.update(millis(), soil, sensorOk, tankHasWater);
  digitalWrite(PUMP_PIN, pump ? PUMP_ON : PUMP_OFF);

  if (pump != lastPump) {
    Serial.printf(">>> Pump %s\n", pump ? "ON" : "OFF");
    lastPump = pump;
  }
  Serial.printf("soil %3.0f %%  (%d mV)  tank %s  pump %s  reason: %s\n",
                soil, mv, tankHasWater ? "ok" : "EMPTY",
                pump ? "ON " : "off", reasonText(controller.reason));
}
