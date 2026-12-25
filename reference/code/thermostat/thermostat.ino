// A small thermostat: the fan runs when the room is too hot.
// Wiring: DHT22 DATA -> GPIO 6 (like Lab 1.5)
//         GPIO 15 -> 220 ohm resistor -> LED (+), LED (-) -> GND. The LED is our fan.

#include <DHT.h>

const int FAN_PIN = 15;
const float TOO_HOT = 30.0;            // degrees Celsius
const unsigned long PAUSE = 2000;      // milliseconds

DHT sensor(6, DHT22);
unsigned long lastRead = 0;
bool fanOn = false;

void setup() {
  Serial.begin(115200);
  pinMode(FAN_PIN, OUTPUT);
  sensor.begin();
}

void loop() {
  unsigned long now = millis();
  if (now - lastRead < PAUSE) return;
  lastRead = now;

  float t = sensor.readTemperature();
  if (isnan(t)) {
    Serial.println("No answer from the sensor");
    return;
  }

  fanOn = t > TOO_HOT;
  digitalWrite(FAN_PIN, fanOn ? HIGH : LOW);
  Serial.printf("%.1f C, fan %s\n", t, fanOn ? "ON" : "OFF");
}
