// Lab 7.1 - Count production and calculate OEE
//
// Wiring (practice with buttons, all to GND):
//   GPIO 7  = a piece passes the sensor (real life: proximity sensor)
//   GPIO 47 = this piece is bad (reject button)
//   GPIO 6  = machine is running (a switch. Closed = running)
//
// A real 24 V proximity sensor needs an optocoupler. See the lesson.

#include "oee.h"

const int COUNT_PIN = 7;
const int REJECT_PIN = 47;
const int RUN_PIN = 6;

const float IDEAL_SECONDS = 2.0;         // the best speed: 1 piece in 2 seconds
const unsigned long STEADY_TIME = 30;    // ms, for a clean signal

struct Input {                           // one clean digital input
  int pin;
  int lastReading = HIGH;
  int state = HIGH;
  unsigned long changedAt = 0;

  // Returns true one time when the signal goes from OFF to ON
  bool pressed() {
    int reading = digitalRead(pin);
    if (reading != lastReading) {
      lastReading = reading;
      changedAt = millis();
    }
    if (reading != state && millis() - changedAt >= STEADY_TIME) {
      state = reading;
      return state == LOW;
    }
    return false;
  }
};

Input countInput = {COUNT_PIN};
Input rejectInput = {REJECT_PIN};

uint32_t total = 0;
uint32_t rejected = 0;
unsigned long shiftStart = 0;
unsigned long runTime = 0;               // milliseconds
unsigned long lastLoop = 0;
unsigned long lastReport = 0;

void setup() {
  Serial.begin(115200);
  pinMode(COUNT_PIN, INPUT_PULLUP);
  pinMode(REJECT_PIN, INPUT_PULLUP);
  pinMode(RUN_PIN, INPUT_PULLUP);
  shiftStart = lastLoop = millis();
}

void loop() {
  unsigned long now = millis();

  bool running = digitalRead(RUN_PIN) == LOW;
  if (running) runTime += now - lastLoop;
  lastLoop = now;

  if (countInput.pressed()) total++;
  if (rejectInput.pressed() && rejected < total) rejected++;

  if (now - lastReport >= 5000) {
    lastReport = now;

    OeeInput in;
    in.plannedMinutes = (now - shiftStart) / 60000.0;
    in.runMinutes = runTime / 60000.0;
    in.idealSecondsPerPiece = IDEAL_SECONDS;
    in.totalPieces = total;
    in.goodPieces = total - rejected;
    OeeResult r = calculateOee(in);

    Serial.printf("%s  total %lu  bad %lu  |  A %.0f%%  P %.0f%%  Q %.0f%%  OEE %.0f%%\n",
                  running ? "RUN " : "STOP", (unsigned long)total, (unsigned long)rejected,
                  r.availability * 100, r.performance * 100, r.quality * 100, r.oee * 100);
  }
}
