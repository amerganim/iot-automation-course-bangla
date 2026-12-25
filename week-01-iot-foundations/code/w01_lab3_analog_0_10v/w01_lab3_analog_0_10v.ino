// Lab 1.3 - Read a 0-10 V industrial sensor
//
// Example sensor: pressure transmitter. 0 V = 0 bar, 10 V = 100 bar.
// ESP32-S3 can only read up to about 3.1 V. So we use two resistors.
//
// Wiring (real sensor):
//   sensor 0-10 V output -> R1 (27k) -> GPIO 4 -> R2 (10k) -> GND
//   sensor GND -> ESP32 GND
//
// Wiring (practice without a sensor):
//   10k potentiometer: one side 3V3, other side GND, middle pin -> GPIO 4

const int SENSOR_PIN = 4;
const float R1 = 27000.0;        // ohm, between the sensor and GPIO 4
const float R2 = 10000.0;        // ohm, between GPIO 4 and GND
const float MAX_PRESSURE = 100;  // bar at 10 V

// Read 32 times and take the average. This makes the value calm.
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
  float pinVolts = readPinVolts(SENSOR_PIN);
  float sensorVolts = pinVolts * (R1 + R2) / R2;       // undo the divider
  float pressure = sensorVolts / 10.0 * MAX_PRESSURE;  // volts to bar

  Serial.print("Pin: ");
  Serial.print(pinVolts, 3);
  Serial.print(" V   Sensor: ");
  Serial.print(sensorVolts, 2);
  Serial.print(" V   Pressure: ");
  Serial.print(pressure, 1);
  Serial.println(" bar");

  delay(1000);
}
