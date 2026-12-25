// The brain of the irrigation controller.
// There is no hardware code here. So we can test it on a PC.
#pragma once
#include <stdint.h>

struct IrrigationSettings {
  float startBelow = 35.0f;                      // soil drier than this: start (%)
  float stopAbove = 60.0f;                       // soil wetter than this: stop (%)
  uint32_t maxRunMs = 10UL * 60UL * 1000UL;      // run 10 minutes at most
  uint32_t restMs = 30UL * 60UL * 1000UL;        // then rest 30 minutes
  uint8_t maxTimeouts = 3;                       // after 3 bad runs: lock
};

enum PumpReason {
  REASON_SOIL_OK,        // nothing to do
  REASON_SOIL_DRY,       // pump is running
  REASON_SOIL_WET,       // pump finished its job
  REASON_MAX_TIME,       // pump ran too long
  REASON_RESTING,        // the water is going down into the soil
  REASON_TANK_EMPTY,     // no water: a dry pump can burn
  REASON_SENSOR_FAULT,   // we cannot trust the sensor
  REASON_LOCKED          // something is broken. A person must check.
};

inline const char *reasonText(PumpReason reason) {
  switch (reason) {
    case REASON_SOIL_OK:      return "soil is ok";
    case REASON_SOIL_DRY:     return "soil is dry";
    case REASON_SOIL_WET:     return "soil is wet now";
    case REASON_MAX_TIME:     return "maximum time";
    case REASON_RESTING:      return "resting";
    case REASON_TANK_EMPTY:   return "tank is empty";
    case REASON_SENSOR_FAULT: return "sensor fault";
    default:                  return "LOCKED, please check";
  }
}

class IrrigationController {
 public:
  IrrigationSettings settings;
  bool pumpOn = false;
  PumpReason reason = REASON_SOIL_OK;

  // Call this again and again. It returns true when the pump must be ON.
  bool update(uint32_t now, float soil, bool sensorOk, bool tankHasWater) {
    // 1) Safety first
    if (locked) return stop(now, REASON_LOCKED);
    if (!sensorOk) return stop(now, REASON_SENSOR_FAULT);
    if (!tankHasWater) return stop(now, REASON_TANK_EMPTY);

    // 2) The pump is running. Must it stop?
    if (pumpOn) {
      if (soil >= settings.stopAbove) {
        timeouts = 0;                            // a good run
        return stop(now, REASON_SOIL_WET);
      }
      if (now - startedAt >= settings.maxRunMs) {
        timeouts++;                              // long run, but soil is not wet
        if (timeouts >= settings.maxTimeouts) {
          locked = true;
          return stop(now, REASON_LOCKED);
        }
        return stop(now, REASON_MAX_TIME);
      }
      return true;
    }

    // 3) The pump is stopped. Must it start?
    if (hasRun && now - stoppedAt < settings.restMs) {
      reason = REASON_RESTING;
      return false;
    }
    if (soil < settings.startBelow) {
      pumpOn = true;
      startedAt = now;
      reason = REASON_SOIL_DRY;
      return true;
    }
    reason = REASON_SOIL_OK;
    return false;
  }

  // To remember the lock after a power cut: save isLocked(), and call lock() at the start.
  bool isLocked() const { return locked; }
  void lock() { locked = true; }

  // A person checked the pump, the pipe and the sensor.
  void unlock() {
    locked = false;
    timeouts = 0;
  }

 private:
  uint32_t startedAt = 0;
  uint32_t stoppedAt = 0;
  uint8_t timeouts = 0;
  bool hasRun = false;
  bool locked = false;

  bool stop(uint32_t now, PumpReason why) {
    if (pumpOn) {
      pumpOn = false;
      stoppedAt = now;
      hasRun = true;
    }
    reason = why;
    return false;
  }
};
