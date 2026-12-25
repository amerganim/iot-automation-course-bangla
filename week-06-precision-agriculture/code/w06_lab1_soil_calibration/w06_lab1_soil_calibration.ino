// Lab 6.1 - Calibrate a soil moisture sensor
//
// The sensor gives a voltage, not a percent. Every sensor and every soil
// is different. So we teach the board: this is dry, this is wet.
//
// Wiring: capacitive soil sensor VCC -> 3V3, GND -> GND, AOUT -> GPIO 4
//
// Serial Monitor:
//   d = the sensor is in dry soil now. Save it.
//   w = the sensor is in wet soil now. Save it.

#include <Preferences.h>

const int SOIL_PIN = 4;
Preferences memory;
int dryMv = 2600;                        // start values. Yours will be different.
int wetMv = 1100;

int readMilliVolts() {
  long sum = 0;
  for (int i = 0; i < 50; i++) {
    sum += analogReadMilliVolts(SOIL_PIN);
    delay(2);
  }
  return sum / 50;
}

float toPercent(int mv) {
  float percent = 100.0 * (dryMv - mv) / (dryMv - wetMv);   // dry = 0, wet = 100
  return constrain(percent, 0.0f, 100.0f);
}

void setup() {
  Serial.begin(115200);
  memory.begin("soil", false);
  dryMv = memory.getInt("dry", dryMv);
  wetMv = memory.getInt("wet", wetMv);
  Serial.println("Type d in dry soil. Type w in wet soil.");
}

void loop() {
  int mv = readMilliVolts();

  if (Serial.available()) {
    char key = Serial.read();
    if (key == 'd') {
      dryMv = mv;
      memory.putInt("dry", dryMv);
      Serial.printf("Saved: dry = %d mV\n", dryMv);
    }
    if (key == 'w') {
      wetMv = mv;
      memory.putInt("wet", wetMv);
      Serial.printf("Saved: wet = %d mV\n", wetMv);
    }
  }

  if (dryMv - wetMv < 200) {
    Serial.printf("%d mV. Dry and wet are too close. Calibrate again.\n", mv);
  } else {
    Serial.printf("%d mV  ->  %.0f %% moisture\n", mv, toPercent(mv));
  }
  delay(1000);
}
