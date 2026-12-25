// The brain of the pH controller for hydroponics.
// Rule: small dose, then wait, then measure again.
#pragma once
#include <stdint.h>

struct PhSettings {
  float low = 5.5f;                 // lower than this: add base
  float high = 6.5f;                // higher than this: add acid
  uint32_t doseMs = 500;            // pump time for one small dose
  uint32_t mixMs = 60000;           // wait 1 minute. The liquid must mix.
  uint8_t maxDosesPerHour = 10;     // more than this means a problem
};

enum DosePump { PUMP_NONE, PUMP_BASE, PUMP_ACID };

class PhController {
 public:
  PhSettings settings;
  bool locked = false;              // true = a person must check
  uint8_t dosesThisHour = 0;

  // Call this again and again. It tells you which pump must be ON now.
  DosePump update(uint32_t now, float ph, bool sensorOk) {
    if (!started) {                 // the board has just started. Maybe the power went off
      started = true;               // after a dose. So first wait one mixing time.
      hourStart = doseStart = now;
    }
    if (now - hourStart >= 3600000UL) {
      hourStart = now;
      dosesThisHour = 0;
    }

    if (locked || !sensorOk) {      // never dose without a good sensor
      active = PUMP_NONE;
      return PUMP_NONE;
    }

    if (active != PUMP_NONE) {      // a dose is running
      if (now - doseStart < settings.doseMs) return active;
      active = PUMP_NONE;
      return PUMP_NONE;
    }

    if (now - doseStart < settings.mixMs) return PUMP_NONE;   // mixing

    DosePump wanted = PUMP_NONE;
    if (ph < settings.low) wanted = PUMP_BASE;
    if (ph > settings.high) wanted = PUMP_ACID;
    if (wanted == PUMP_NONE) return PUMP_NONE;

    if (dosesThisHour >= settings.maxDosesPerHour) {
      locked = true;                // empty bottle? bad sensor? broken pipe?
      return PUMP_NONE;
    }
    dosesThisHour++;
    doseStart = now;
    active = wanted;
    return active;
  }

  void unlock() {
    locked = false;
    dosesThisHour = 0;
  }

 private:
  uint32_t hourStart = 0;
  uint32_t doseStart = 0;
  bool started = false;
  DosePump active = PUMP_NONE;
};
