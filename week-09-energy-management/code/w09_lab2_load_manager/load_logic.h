// Keeps the total power under a limit.
// It turns off the least important machine first.
#pragma once
#include <stdint.h>

struct Load {
  const char *name;
  int pin;
  float watts;               // how much power it needs
  int priority;              // 1 = most important, 9 = least important
  bool on = true;
  uint32_t changedAt = 0;
};

class LoadManager {
 public:
  float limitWatts = 2000;
  float marginWatts = 200;       // free space that must stay
  uint32_t stepMs = 5000;        // wait after every change
  uint32_t minOffMs = 60000;     // a machine must rest before it starts again

  // Returns the number of the load that changed, or -1.
  int update(uint32_t now, float totalWatts, Load loads[], int count) {
    if (hasChanged && now - lastChange < stepMs) return -1;

    int pick = -1;
    if (totalWatts > limitWatts) {
      for (int i = 0; i < count; i++) {          // find the least important ON load
        if (loads[i].on && (pick < 0 || loads[i].priority > loads[pick].priority)) pick = i;
      }
      if (pick >= 0) change(now, loads[pick], false);
      return pick;
    }

    for (int i = 0; i < count; i++) {            // find the most important OFF load
      if (!loads[i].on && (pick < 0 || loads[i].priority < loads[pick].priority)) pick = i;
    }
    if (pick < 0) return -1;
    bool rested = now - loads[pick].changedAt >= minOffMs;
    bool enoughSpace = totalWatts + loads[pick].watts <= limitWatts - marginWatts;
    if (!rested || !enoughSpace) return -1;
    change(now, loads[pick], true);
    return pick;
  }

 private:
  bool hasChanged = false;
  uint32_t lastChange = 0;

  void change(uint32_t now, Load &load, bool on) {
    load.on = on;
    load.changedAt = now;
    lastChange = now;
    hasChanged = true;
  }
};
