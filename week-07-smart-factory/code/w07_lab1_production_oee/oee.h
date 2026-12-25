// OEE = Availability x Performance x Quality
// It answers: how well do we use this machine?
#pragma once
#include <stdint.h>

struct OeeInput {
  float plannedMinutes;         // time when the machine must work
  float runMinutes;             // time when it really worked
  float idealSecondsPerPiece;   // best speed of the machine
  uint32_t totalPieces;         // all pieces
  uint32_t goodPieces;          // good pieces only
};

struct OeeResult {
  float availability = 0;       // 0.0 to 1.0
  float performance = 0;
  float quality = 0;
  float oee = 0;
};

inline OeeResult calculateOee(const OeeInput &in) {
  OeeResult out;
  if (in.plannedMinutes <= 0 || in.runMinutes <= 0 || in.totalPieces == 0) return out;

  out.availability = in.runMinutes / in.plannedMinutes;
  out.performance = in.idealSecondsPerPiece * in.totalPieces / (in.runMinutes * 60.0f);
  out.quality = (float)in.goodPieces / in.totalPieces;
  out.oee = out.availability * out.performance * out.quality;
  return out;
}
