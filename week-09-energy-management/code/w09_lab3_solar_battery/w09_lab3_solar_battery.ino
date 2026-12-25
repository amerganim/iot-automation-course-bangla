// Lab 9.3 - Solar battery monitor (12 V DC)
//
// Library: "Adafruit INA219"
// Wiring : INA219 VCC -> 3V3, GND -> GND (also battery minus), SDA -> 8, SCL -> 9
//          battery plus -> fuse -> INA219 VIN+,  INA219 VIN- -> relay COM
//          relay NO -> load plus,  load minus -> battery minus,  relay IN -> GPIO 41
// The INA219 comes before the relay: it must see the battery also when the load is off.
// The normal INA219 module can measure up to 26 V and 3.2 A.
//
// Safety: a 12 V battery can start a fire in a short circuit. Always use a fuse.

#include <Wire.h>
#include <Adafruit_INA219.h>
#include "battery_logic.h"

const int LOAD_PIN = 41;

// Many relay modules turn on with LOW. Then change these two lines.
const int RELAY_ON = HIGH;
const int RELAY_OFF = LOW;

Adafruit_INA219 ina219;
BatteryGuard guard;
float usedWattHours = 0;
unsigned long lastRead = 0;

void setup() {
  // Safe start: the load is OFF until the first good measurement.
  // The ESP32 ignores digitalWrite before pinMode, so pinMode comes first.
  pinMode(LOAD_PIN, OUTPUT);
  digitalWrite(LOAD_PIN, RELAY_OFF);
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
  digitalWrite(LOAD_PIN, loadOn ? RELAY_ON : RELAY_OFF);

  Serial.printf("%.2f V  %.2f A  %.1f W  used %.2f Wh  load %s\n",
                volts, amps, watts, usedWattHours, loadOn ? "on" : "OFF (battery is low)");
}
