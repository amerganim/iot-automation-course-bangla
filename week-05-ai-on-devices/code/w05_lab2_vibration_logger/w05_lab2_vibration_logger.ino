// Lab 5.2 - Collect vibration data for machine learning
//
// Library: "Adafruit MPU6050" (install all dependencies too)
// Wiring : MPU6050 VCC -> 3V3, GND -> GND, SDA -> GPIO 8, SCL -> GPIO 9
//          Fix the sensor hard on a small fan or motor.
//
// Steps:
//   1) Fan is normal. Type 0. Collect 100 lines.
//   2) Put a small piece of tape on one fan blade. Type 1. Collect 100 lines.
//   3) Copy the lines from the Serial Monitor to a file: my_data.csv
//   4) Train:  python tools/train_vibration_model.py my_data.csv
//
// Safety: use a small USB or 12 V DC fan. Do not touch the moving blades.

#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include "features.h"

const int SAMPLES = 200;                 // 200 readings in one second
const unsigned long SAMPLE_TIME = 5000;  // microseconds between readings

Adafruit_MPU6050 mpu;
float ax[SAMPLES], ay[SAMPLES], az[SAMPLES];
int label = -1;                          // -1 = do not print yet

void collectOneSecond() {
  unsigned long next = micros();
  for (int i = 0; i < SAMPLES; i++) {
    while ((long)(micros() - next) < 0) {}   // wait for the exact time
    next += SAMPLE_TIME;
    sensors_event_t accel, gyro, temp;
    mpu.getEvent(&accel, &gyro, &temp);
    ax[i] = accel.acceleration.x;
    ay[i] = accel.acceleration.y;
    az[i] = accel.acceleration.z;
  }
}

void setup() {
  Serial.begin(115200);
  delay(500);
  Wire.begin(8, 9);
  Wire.setClock(400000);
  while (!mpu.begin()) {
    Serial.println("MPU6050 not found. Check the wires.");
    delay(2000);
  }
  mpu.setAccelerometerRange(MPU6050_RANGE_8_G);
  mpu.setFilterBandwidth(MPU6050_BAND_94_HZ);
  Serial.println("Type 0 (normal), 1 (problem) or s (stop).");
}

void loop() {
  if (Serial.available()) {
    char key = Serial.read();
    if (key == '0' || key == '1') {
      label = key - '0';
      Serial.println("rms_x,rms_y,rms_z,peak,crest,label");
    }
    if (key == 's') label = -1;
  }
  if (label < 0) return;

  collectOneSecond();
  Features f = calculateFeatures(ax, ay, az, SAMPLES);
  Serial.printf("%.4f,%.4f,%.4f,%.4f,%.3f,%d\n", f.rmsX, f.rmsY, f.rmsZ, f.peak, f.crest, label);
}
