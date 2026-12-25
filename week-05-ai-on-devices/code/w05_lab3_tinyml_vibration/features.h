// Changes many raw numbers into 5 useful numbers (features).
// The same file is used for training and for the final program.
#pragma once
#include <math.h>

struct Features {
  float rmsX, rmsY, rmsZ;     // strength of vibration on every axis (m/s2)
  float peak;                 // the biggest hit
  float crest;                // peak / rms. High = short hard hits (bad bearing)
};

inline float averageOf(const float values[], int count) {
  float sum = 0;
  for (int i = 0; i < count; i++) sum += values[i];
  return sum / count;
}

inline Features calculateFeatures(const float x[], const float y[], const float z[], int count) {
  // Remove the average. Then gravity (9.8 m/s2) is gone.
  float mx = averageOf(x, count), my = averageOf(y, count), mz = averageOf(z, count);
  float sx = 0, sy = 0, sz = 0, biggest = 0;

  for (int i = 0; i < count; i++) {
    float dx = x[i] - mx, dy = y[i] - my, dz = z[i] - mz;
    sx += dx * dx;
    sy += dy * dy;
    sz += dz * dz;
    float size = sqrtf(dx * dx + dy * dy + dz * dz);
    if (size > biggest) biggest = size;
  }

  Features f;
  f.rmsX = sqrtf(sx / count);
  f.rmsY = sqrtf(sy / count);
  f.rmsZ = sqrtf(sz / count);
  f.peak = biggest;
  float total = sqrtf((sx + sy + sz) / count);
  f.crest = total > 0.001f ? biggest / total : 0;
  return f;
}
