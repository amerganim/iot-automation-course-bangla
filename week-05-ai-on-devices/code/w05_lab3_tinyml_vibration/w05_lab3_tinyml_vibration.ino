// Lab 5.3 - Run your trained model on the ESP32 (TinyML)
//
// The model is in model.h. Python made this file from your data.
// The board decides by itself. It does not need the internet.
//
// Wiring: the same as Lab 5.2, and a buzzer or LED on GPIO 39.

#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include "features.h"
#include "model.h"

const int SAMPLES = 200;
const unsigned long SAMPLE_TIME = 5000;
const int ALARM_PIN = 39;
const int NEED_IN_ROW = 3;               // 3 bad seconds one after another. Real machine: 10

Adafruit_MPU6050 mpu;
float ax[SAMPLES], ay[SAMPLES], az[SAMPLES];
int badInRow = 0;

void collectOneSecond() {
  unsigned long next = micros();
  for (int i = 0; i < SAMPLES; i++) {
    while ((long)(micros() - next) < 0) {}
    next += SAMPLE_TIME;
    sensors_event_t accel, gyro, temp;
    mpu.getEvent(&accel, &gyro, &temp);
    ax[i] = accel.acceleration.x;
    ay[i] = accel.acceleration.y;
    az[i] = accel.acceleration.z;
  }
}

// Returns a number from 0 to 1. 0 = normal, 1 = problem.
float predict(const Features &f) {
  const float input[MODEL_INPUTS] = {f.rmsX, f.rmsY, f.rmsZ, f.peak, f.crest};
  float sum = MODEL_BIAS;
  for (int i = 0; i < MODEL_INPUTS; i++) {
    sum += MODEL_WEIGHT[i] * (input[i] - MODEL_MEAN[i]) / MODEL_STD[i];
  }
  return 1.0f / (1.0f + expf(-sum));
}

void setup() {
  Serial.begin(115200);
  pinMode(ALARM_PIN, OUTPUT);
  Wire.begin(8, 9);
  Wire.setClock(400000);
  while (!mpu.begin()) {
    Serial.println("MPU6050 not found. Check the wires.");
    delay(2000);
  }
  mpu.setAccelerometerRange(MPU6050_RANGE_8_G);
  mpu.setFilterBandwidth(MPU6050_BAND_94_HZ);
}

void loop() {
  collectOneSecond();
  Features f = calculateFeatures(ax, ay, az, SAMPLES);

  unsigned long start = micros();
  float problem = predict(f);
  unsigned long time = micros() - start;

  badInRow = problem > 0.5f ? badInRow + 1 : 0;
  bool alarm = badInRow >= NEED_IN_ROW;
  digitalWrite(ALARM_PIN, alarm ? HIGH : LOW);

  Serial.printf("problem: %3.0f %%   thinking time: %lu us   %s\n",
                problem * 100, time, alarm ? "ALARM" : "ok");
}
