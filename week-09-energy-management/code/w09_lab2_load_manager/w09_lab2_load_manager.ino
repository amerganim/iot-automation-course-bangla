// Lab 9.2 - Keep the power under a limit (load management)
//
// Too much power at one time costs money and can trip the main breaker.
// The board turns off less important machines for a short time.
//
// Practice without 220 V:
//   potentiometer on GPIO 4 = power of other machines (0 to 3000 W)
//   three LEDs (220 ohm) on GPIO 41, 42 and 15 = our three machines

#include "load_logic.h"

const int POT_PIN = 4;

Load loads[] = {
  // name, pin, watts, priority (1 = most important)
  {"water pump", 41, 750, 1},
  {"air cooler", 42, 900, 2},
  {"water heater", 15, 1000, 3},
};
const int LOAD_COUNT = sizeof(loads) / sizeof(loads[0]);

LoadManager manager;
unsigned long lastRead = 0;

float readOtherPower() {
  return analogReadMilliVolts(POT_PIN) / 3100.0 * 3000.0;
}

void setup() {
  Serial.begin(115200);
  for (Load &load : loads) {
    pinMode(load.pin, OUTPUT);
    digitalWrite(load.pin, HIGH);
  }
  manager.limitWatts = 3500;
  manager.minOffMs = 15000;              // 15 seconds for the lab. Real life: minutes.
}

void loop() {
  if (millis() - lastRead < 1000) return;
  lastRead = millis();

  // In real life, one energy meter gives you the total.
  float total = readOtherPower();
  for (const Load &load : loads) {
    if (load.on) total += load.watts;
  }

  int changed = manager.update(millis(), total, loads, LOAD_COUNT);
  if (changed >= 0) {
    Load &load = loads[changed];
    digitalWrite(load.pin, load.on ? HIGH : LOW);
    Serial.printf(">>> %s is %s\n", load.name, load.on ? "ON again" : "OFF to save power");
  }

  Serial.printf("total %4.0f W  limit %.0f W  |", total, manager.limitWatts);
  for (const Load &load : loads) {
    Serial.printf(" %s:%s", load.name, load.on ? "on" : "OFF");
  }
  Serial.println();
}
