// Lab 9.3 - Solar battery monitor (12 V DC)
//
// Library: "Adafruit INA219"
// Wiring : INA219 VCC -> 3V3, GND -> GND (also battery minus), SDA -> 8, SCL -> 9
//          battery plus -> fuse -> INA219 VIN+,  INA219 VIN- -> load plus
//          relay for the load -> GPIO 40
// The normal INA219 module can measure up to 26 V and 3.2 A.
//
// Safety: a 12 V battery can start a fire in a short circuit. Always use a fuse.

#include <Wire.h>
#include <Adafruit_INA219.h>
#include "battery_logic.h"

const int LOAD_PIN = 40;

Adafruit_INA219 ina219;
BatteryGuard guard;
float usedWattHours = 0;
unsigned long lastRead = 0;

void setup() {
  digitalWrite(LOAD_PIN, HIGH);
  pinMode(LOAD_PIN, OUTPUT);
  Serial.begin(115200);
  Wire.begin(8, 9);
  while (!ina219.begin()) {
    Serial.println("INA219 not found. Check the wires.");
    delay(2000);
  }
  lastRead = millis();
}

void loop() {
  if (millis() - lastRead < 1000) return;
  float hours = (millis() - lastRead) / 3600000.0;
  lastRead = millis();

  float volts = ina219.getBusVoltage_V() + ina219.getShuntVoltage_mV() / 1000.0;
  float amps = ina219.getCurrent_mA() / 1000.0;
  float watts = volts * amps;
  usedWattHours += watts * hours;        // energy = power x time

  bool loadOn = guard.update(millis(), volts);
  digitalWrite(LOAD_PIN, loadOn ? HIGH : LOW);

  Serial.printf("%.2f V  %.2f A  %.1f W  used %.2f Wh  load %s\n",
                volts, amps, watts, usedWattHours, loadOn ? "on" : "OFF (battery is low)");
}
