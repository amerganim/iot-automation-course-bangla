// Alarm rule for a cold room.
// The door opens for one minute: this is normal, no alarm.
// The temperature stays bad for 5 minutes: alarm.
#pragma once
#include <stdint.h>

class ColdAlarm {
 public:
  float low = 2.0f;               // many vaccines need 2 to 8 C
  float high = 8.0f;
  uint32_t waitMs = 300000;       // 5 minutes

  bool update(uint32_t now, float temperature) {
    bool bad = temperature < low || temperature > high;
    if (!bad) {
      wasBad = false;
      return false;
    }
    if (!wasBad) {
      wasBad = true;
      badSince = now;
    }
    return now - badSince >= waitMs;
  }

 private:
  bool wasBad = false;
  uint32_t badSince = 0;
};
