// Orders from a person or from the server.
// They change only what the rules "see". The safety rules always stay on.
// There is no hardware code here. So we can test it on a PC.
#pragma once
#include <stdint.h>

class Orders {
 public:
  bool autoMode = true;

  // "Water now." 0 means: stop now.
  void waterNow(uint32_t now, uint32_t ms) {
    waterStart = now;
    waterMs = ms;
    watering = true;
  }

  // "Rain is coming, do not start." 0 means: forget it.
  void skip(uint32_t now, uint32_t ms) {
    skipStart = now;
    skipMs = ms;
  }

  // The controller gets this number in place of the real soil value.
  float soilForRules(uint32_t now, float soil) {
    if (skipMs > 0 && now - skipStart >= skipMs) skipMs = 0;
    if (watering) {
      if (now - waterStart < waterMs) return 0;    // "very dry": please start
      watering = false;
      return 100;                                  // the time is over: stop
    }
    if (!autoMode || skipMs > 0) return 100;       // "very wet": do not start
    return soil;
  }

 private:
  bool watering = false;
  uint32_t waterStart = 0, waterMs = 0;
  uint32_t skipStart = 0, skipMs = 0;
};
