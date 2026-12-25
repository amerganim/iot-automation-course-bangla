// Lab 1.4 - Read a 4-20 mA industrial sensor
//
// Example sensor: temperature transmitter. 4 mA = 0 C, 20 mA = 100 C.
// A 120 ohm resistor changes the current into a voltage: V = I x R
//   4 mA -> 0.48 V        20 mA -> 2.40 V
//
// Wiring: sensor current output -> GPIO 5
//         120 ohm (1%) resistor from GPIO 5 to GND
//         sensor GND -> ESP32 GND
//
// Practice without a sensor: use a potentiometer on GPIO 5.

const int SENSOR_PIN = 5;
const float R_SHUNT = 120.0;     // ohm. Measure your resistor and write it here.
const float VALUE_AT_4MA = 0.0;
const float VALUE_AT_20MA = 100.0;

float readPinVolts(int pin) {
  long sum = 0;
  for (int i = 0; i < 32; i++) {
    sum += analogReadMilliVolts(pin);
    delay(1);
  }
  return sum / 32.0 / 1000.0;
}

void setup() {
  Serial.begin(115200);
}

void loop() {
  float volts = readPinVolts(SENSOR_PIN);
  float milliAmps = volts / R_SHUNT * 1000.0;     // I = V / R

  Serial.print("Current: ");
  Serial.print(milliAmps, 2);
  Serial.print(" mA   ");

  // A good sensor never sends less than 4 mA. So a low value means a problem.
  if (milliAmps < 3.6) {
    Serial.println("FAULT: wire is broken or sensor has no power");
  } else if (milliAmps > 21.0) {
    Serial.println("FAULT: short circuit or bad sensor");
  } else {
    float value = VALUE_AT_4MA + (milliAmps - 4.0) * (VALUE_AT_20MA - VALUE_AT_4MA) / 16.0;
    Serial.print("Temperature: ");
    Serial.print(value, 1);
    Serial.println(" C");
  }

  delay(1000);
}
