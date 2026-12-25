// Lab 5.1 - Find a strange value without a fixed limit
//
// The program first learns what is normal. Then it finds strange values.
// No wiring is needed. We make a practice signal (motor temperature).
//
// Open the Serial Monitor. Type x and press Enter: the motor gets hot.
//                          Type r and press Enter: learn again.

#include "anomaly.h"

AnomalyDetector detector;
unsigned long hotUntil = 0;
bool alarmOn = false;

float readMotorTemperature() {
  float value = 50.0 + random(-100, 101) / 100.0;     // normal: 49 to 51 C
  if (millis() < hotUntil) value += 12.0;             // problem: 12 C hotter
  return value;
}

void setup() {
  Serial.begin(115200);
  detector.minSpread = 0.3;
  Serial.println("Learning for 60 readings. Please wait 30 seconds.");
}

void loop() {
  if (Serial.available()) {
    char key = Serial.read();
    if (key == 'x') hotUntil = millis() + 10000;
    if (key == 'r') detector.reset();
  }

  float value = readMotorTemperature();
  bool alarm = detector.update(value);

  Serial.printf("value %.2f  normal %.2f  spread %.2f  score %.1f  %s\n",
                value, detector.mean, detector.spread, detector.score,
                detector.isLearning() ? "learning" : (alarm ? "ALARM" : "ok"));

  if (alarm && !alarmOn) Serial.println(">>> Send one message to the engineer <<<");
  alarmOn = alarm;

  delay(500);
}
