// Is the water really moving?
// Pump is ON but no water = broken pump, closed valve, air in the pipe or empty tank.
#pragma once
#include <stdint.h>

class FlowGuard {
 public:
  uint32_t startupMs = 15000;       // water needs some time to arrive
  uint32_t windowMs = 5000;         // check every 5 seconds
  uint32_t minPulses = 10;          // fewer pulses than this = no water
  bool fault = false;               // stays true until a person clears it

  bool update(uint32_t now, bool pumpOn, uint32_t totalPulses) {
    if (fault) return true;
    if (!pumpOn) {
      wasOn = false;
      return false;
    }
    if (!wasOn) {
      wasOn = true;
      windowStart = now + startupMs;
      windowPulses = totalPulses;
      waiting = true;
      return false;
    }
    if (waiting) {                                  // the pump has just started
      if ((int32_t)(now - windowStart) < 0) return false;
      waiting = false;
      windowStart = now;
      windowPulses = totalPulses;
      return false;
    }
    if (now - windowStart >= windowMs) {
      if (totalPulses - windowPulses < minPulses) fault = true;
      windowStart = now;
      windowPulses = totalPulses;
    }
    return fault;
  }

  void clear() {
    fault = false;
    wasOn = false;
  }

 private:
  bool wasOn = false;
  bool waiting = false;
  uint32_t windowStart = 0;
  uint32_t windowPulses = 0;
};
