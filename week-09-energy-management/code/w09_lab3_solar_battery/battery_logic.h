// Protects a battery. A very empty battery dies early.
#pragma once
#include <stdint.h>

class BatteryGuard {
 public:
  // Numbers for a 12 V lead-acid battery. For an adapter see the table in Lab 9.3.
  float cutVolts = 11.8f;        // lower than this: turn off the load
  float returnVolts = 12.6f;     // higher than this: turn it on again
  uint32_t waitMs = 10000;       // a motor start makes a short voltage drop. Wait.

  bool loadOn = true;

  bool update(uint32_t now, float volts) {
    if (!started) {              // first measurement: is the battery empty? Then stay off.
      started = true;
      loadOn = volts >= cutVolts;
    }
    bool wantChange = loadOn ? volts < cutVolts : volts > returnVolts;
    if (!wantChange) {
      timing = false;
      return loadOn;
    }
    if (!timing) {
      timing = true;
      since = now;
    }
    if (now - since >= waitMs) {
      loadOn = !loadOn;
      timing = false;
    }
    return loadOn;
  }

 private:
  bool started = false;
  bool timing = false;
  uint32_t since = 0;
};
