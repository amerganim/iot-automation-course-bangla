// Finds strange values. It learns by itself what is normal.
// There is no hardware code here. So we can test it on a PC.
#pragma once
#include <math.h>

class AnomalyDetector {
 public:
  float learnSpeed = 0.02f;   // 0.01 = learns slowly, 0.1 = learns fast
  float limit = 4.0f;         // alarm when the score is higher than this
  float minSpread = 0.1f;     // smallest normal change. It stops false alarms.
  int learnCount = 60;        // the first 60 readings are only for learning
  int needInRow = 3;          // 3 strange readings one after another = alarm

  float mean = 0;             // the normal value
  float spread = 0;           // how much the value normally moves
  float score = 0;            // how strange is the last reading?

  bool isLearning() const { return count <= learnCount; }

  void reset() {
    count = 0;
    strangeInRow = 0;
    mean = variance = score = 0;
  }

  // Give it one new reading. It returns true when there is an alarm.
  bool update(float value) {
    count++;
    if (count == 1) {
      mean = value;
      variance = 0;
      return false;
    }

    spread = sqrtf(variance);
    if (spread < minSpread) spread = minSpread;
    score = fabsf(value - mean) / spread;

    bool strange = !isLearning() && score > limit;
    strangeInRow = strange ? strangeInRow + 1 : 0;

    if (!strange) {           // never learn from strange values
      float part = isLearning() ? 1.0f / count : learnSpeed;
      float difference = value - mean;
      mean += part * difference;
      variance = (1 - part) * (variance + part * difference * difference);
    }
    return strangeInRow >= needInRow;
  }

 private:
  long count = 0;
  int strangeInRow = 0;
  float variance = 0;
};
