// Tests for the "brains" of the course projects. They run on a PC. No ESP32 needed.
//
// Build and run:
//   g++ -std=c++17 -Wall -o logic_tests tests/logic_tests.cpp && ./logic_tests

#include <cstdio>
#include <cstdlib>
#include <cmath>
#include "../week-05-ai-on-devices/code/w05_lab1_anomaly_detector/anomaly.h"
#include "../week-05-ai-on-devices/code/w05_lab3_tinyml_vibration/features.h"
#include "../week-05-ai-on-devices/code/w05_lab3_tinyml_vibration/model.h"
#include "../week-06-precision-agriculture/code/w06_lab2_smart_irrigation/irrigation_logic.h"
#include "../week-06-precision-agriculture/code/w06_lab4_ph_dosing/ph_logic.h"
#include "../week-07-smart-factory/code/w07_lab1_production_oee/oee.h"
#include "../week-08-logistics-and-garments/code/w08_lab2_cold_chain_logger/cold_alarm.h"
#include "../week-08-logistics-and-garments/code/w08_lab4_gps_geofence/geofence.h"
#include "../week-09-energy-management/code/w09_lab2_load_manager/load_logic.h"
#include "../week-09-energy-management/code/w09_lab3_solar_battery/battery_logic.h"
#include "../week-12-15-capstone/example-smart-irrigation/firmware/capstone_smart_irrigation/flow_logic.h"
#include "../week-12-15-capstone/example-smart-irrigation/firmware/capstone_smart_irrigation/orders.h"

int passed = 0, failed = 0;
#define CHECK(condition)                                              \
  do {                                                                \
    if (condition) passed++;                                          \
    else { failed++; printf("FAILED line %d: %s\n", __LINE__, #condition); } \
  } while (0)
bool near(double a, double b, double allowed) { return std::fabs(a - b) <= allowed; }

void testIrrigation() {
  IrrigationController c;
  c.settings.maxRunMs = 600000;
  c.settings.restMs = 1800000;
  CHECK(!c.update(1000, 50, true, true));               // soil is ok
  CHECK(c.update(2000, 30, true, true));                // dry: start
  CHECK(c.update(3000, 45, true, true));                // 45 % is between: keep running
  CHECK(!c.update(4000, 61, true, true));               // wet: stop
  CHECK(c.reason == REASON_SOIL_WET);
  CHECK(!c.update(5000, 30, true, true));               // dry again, but it must rest
  CHECK(c.reason == REASON_RESTING);
  CHECK(c.update(4000 + 1800000, 30, true, true));      // rest is over
  CHECK(!c.update(4000 + 1801000, 30, false, true));    // sensor fault stops at once
  CHECK(c.reason == REASON_SENSOR_FAULT);

  IrrigationController tank;
  CHECK(tank.update(1000, 10, true, true));
  CHECK(!tank.update(2000, 10, true, false));           // tank is empty: stop at once
  CHECK(tank.reason == REASON_TANK_EMPTY);

  IrrigationController pipe;                            // broken pipe: soil never gets wet
  pipe.settings.maxRunMs = 1000;
  pipe.settings.restMs = 1000;
  uint32_t now = 1000;
  int starts = 0;
  bool before = false;
  for (int i = 0; i < 100; i++, now += 500) {
    bool on = pipe.update(now, 10, true, true);
    if (on && !before) starts++;
    before = on;
  }
  CHECK(starts == 3);                                   // 3 tries, then it locks
  CHECK(pipe.reason == REASON_LOCKED);
  pipe.unlock();
  CHECK(pipe.update(now + 5000, 10, true, true));

  IrrigationController saved;                           // it was locked before a power cut
  saved.lock();
  CHECK(saved.isLocked());
  CHECK(!saved.update(1000, 10, true, true));           // dry, but still locked
  CHECK(saved.reason == REASON_LOCKED);
  saved.unlock();
  CHECK(!saved.isLocked());
  CHECK(saved.update(2000, 10, true, true));

  IrrigationController old;                             // millis() goes back to 0 after 49 days
  old.settings.maxRunMs = 10000;
  uint32_t end = 0xFFFFFFFF - 2000;
  CHECK(old.update(end, 10, true, true));
  CHECK(old.update(end + 5000, 10, true, true));        // 5 s later, the counter started again
  CHECK(!old.update(end + 10000, 10, true, true));      // still stops after 10 s
}

void testPh() {
  PhController c;
  CHECK(c.update(1000, 5.0, true) == PUMP_NONE);        // after a start: first wait 1 minute
  CHECK(c.update(60999, 5.0, true) == PUMP_NONE);
  CHECK(c.update(61000, 6.0, true) == PUMP_NONE);       // good pH
  CHECK(c.update(62000, 5.0, true) == PUMP_BASE);       // too low
  CHECK(c.update(62400, 5.0, true) == PUMP_BASE);
  CHECK(c.update(62500, 5.0, true) == PUMP_NONE);       // dose is only 0.5 s
  CHECK(c.update(90000, 5.0, true) == PUMP_NONE);       // mixing: wait
  CHECK(c.update(122000, 7.0, true) == PUMP_ACID);      // now it is too high
  CHECK(c.update(122100, 7.0, false) == PUMP_NONE);     // sensor fault: stop at once

  PhController empty;                                   // empty bottle: pH never changes
  uint32_t now = 1000;
  int doses = 0;
  DosePump before = PUMP_NONE;
  for (; now < 3000000; now += 100) {
    DosePump p = empty.update(now, 4.0, true);
    if (p != PUMP_NONE && before == PUMP_NONE) doses++;
    before = p;
  }
  CHECK(doses == 10);
  CHECK(empty.locked);
  empty.unlock();
  CHECK(empty.update(now + 60000, 4.0, true) == PUMP_BASE);
}

void testOee() {
  OeeInput in = {480, 420, 2.0, 11000, 10780};          // the example in the lesson
  OeeResult r = calculateOee(in);
  CHECK(near(r.availability, 0.875, 0.001));
  CHECK(near(r.performance, 0.873, 0.001));
  CHECK(near(r.quality, 0.98, 0.001));
  CHECK(near(r.oee, 0.7486, 0.001));
  OeeInput nothing = {0, 0, 2.0, 0, 0};
  CHECK(calculateOee(nothing).oee == 0);                // no division by zero
}

void testCold() {
  ColdAlarm a;
  CHECK(!a.update(0, 4));
  CHECK(!a.update(60000, 12));                          // the door is open
  CHECK(!a.update(120000, 5));                          // the door is closed again
  CHECK(!a.update(200000, 12));
  CHECK(!a.update(499999, 12));
  CHECK(a.update(500000, 12));                          // bad for 5 minutes
  CHECK(!a.update(510000, 5));

  ColdAlarm broken;                                     // the sensor gives no number
  CHECK(!broken.update(0, NAN));
  CHECK(broken.update(300000, NAN));
}

void testLoads() {
  Load loads[] = {{"pump", 1, 750, 1}, {"cooler", 2, 900, 2}, {"heater", 3, 1000, 3}};
  LoadManager m;
  m.limitWatts = 3500;
  CHECK(m.update(1000, 3000, loads, 3) == -1);          // under the limit
  CHECK(m.update(2000, 4600, loads, 3) == 2);           // heater goes off first
  CHECK(!loads[2].on);
  CHECK(m.update(3000, 3600, loads, 3) == -1);          // wait 5 seconds
  CHECK(m.update(7000, 3600, loads, 3) == 1);           // then the cooler
  CHECK(m.update(70000, 3000, loads, 3) == -1);         // no space for the cooler
  CHECK(m.update(80000, 1500, loads, 3) == 1);          // cooler comes back first
  CHECK(m.update(90000, 2400, loads, 3) == -1);         // heater does not fit (3400 > 3300)
  CHECK(m.update(100000, 2200, loads, 3) == 2);
}

void testBattery() {
  BatteryGuard g;
  CHECK(g.update(0, 12.8f));
  CHECK(g.update(1000, 11.0f));                         // a motor starts: short drop
  CHECK(g.update(3000, 12.5f));
  CHECK(g.update(5000, 11.5f));
  CHECK(!g.update(15000, 11.5f));                       // low for 10 seconds: cut
  CHECK(!g.update(30000, 12.3f));                       // not enough to return
  CHECK(!g.update(40000, 12.8f));
  CHECK(g.update(50000, 12.8f));                        // good for 10 seconds: on again

  BatteryGuard empty;                                   // the board starts with an empty battery
  CHECK(!empty.update(1000, 11.5f));                    // never switch the load on
  CHECK(!empty.update(20000, 12.3f));
  CHECK(!empty.update(30000, 12.8f));
  CHECK(empty.update(40000, 12.8f));                    // the sun came back

  BatteryGuard lesson;                                  // the test of Lab 9.3: a full battery must look empty
  lesson.cutVolts = 15.0f;
  lesson.returnVolts = 16.0f;
  for (uint32_t t = 0; t <= 60000; t += 1000) CHECK(!lesson.update(t, 12.8f));

  BatteryGuard normal, adapter9, adapter12;             // the table for adapters in Lab 9.3
  adapter9.cutVolts = 8.0f;
  adapter9.returnVolts = 8.6f;
  adapter12.cutVolts = 11.0f;
  adapter12.returnVolts = 11.6f;
  for (uint32_t t = 0; t <= 60000; t += 1000) {
    CHECK(!normal.update(t, 9.0f));                     // 9 V looks like an empty battery
    CHECK(adapter9.update(t, 9.0f));
    CHECK(adapter12.update(t, 12.0f));
  }
}

void testAnomaly() {
  AnomalyDetector d;
  d.minSpread = 0.3f;
  unsigned int seed = 5;
  auto noise = [&]() { seed = seed * 1103515245 + 12345; return ((seed >> 16) % 200 - 100.0f) / 100.0f; };
  int falseAlarms = 0;
  for (int i = 0; i < 2000; i++) falseAlarms += d.update(50 + noise());
  CHECK(falseAlarms == 0);
  CHECK(near(d.mean, 50, 0.5));
  CHECK(!d.update(62));                                 // one strange value: no alarm
  CHECK(!d.update(50));
  CHECK(!d.update(62));
  CHECK(!d.update(62));
  CHECK(d.update(62));                                  // three in a row: alarm
  CHECK(near(d.mean, 50, 0.5));                         // it did not learn the bad value
}

void testGeofence() {
  CHECK(near(distanceMeters(23, 90, 24, 90), 111195, 50));   // 1 degree of latitude
  CHECK(distanceMeters(23.5, 90.1, 23.5, 90.1) < 0.01);
  Geofence g(23.8759, 90.3795, 150);
  CHECK(g.update(23.90, 90.40) == 0);
  CHECK(g.update(23.8759, 90.3795) == 1);               // came in
  CHECK(g.update(23.8759 + 0.00140, 90.3795) == 0);     // 156 m: inside the margin
  CHECK(g.update(23.8759 + 0.00200, 90.3795) == -1);    // 222 m: went out
}

void testFeatures() {
  const int N = 200;
  float x[N], y[N], z[N];
  for (int i = 0; i < N; i++) {
    x[i] = 2.0f * sinf(2 * 3.14159265f * 10 * i / N);   // vibration, size 2
    y[i] = 0;
    z[i] = 9.81f;                                       // gravity
  }
  Features f = calculateFeatures(x, y, z, N);
  CHECK(near(f.rmsX, 2 / std::sqrt(2.0), 0.01));
  CHECK(near(f.rmsZ, 0, 0.001));                        // gravity is removed
  CHECK(near(f.crest, std::sqrt(2.0), 0.02));
}

void testModel() {
  FILE *file = fopen("week-05-ai-on-devices/code/vibration_sample.csv", "r");
  CHECK(file != nullptr);
  if (!file) return;
  char line[200];
  int rows = 0, right = 0;
  while (fgets(line, sizeof(line), file)) {
    float v[5];
    int label;
    if (sscanf(line, "%f,%f,%f,%f,%f,%d", &v[0], &v[1], &v[2], &v[3], &v[4], &label) != 6) continue;
    float sum = MODEL_BIAS;
    for (int i = 0; i < MODEL_INPUTS; i++) sum += MODEL_WEIGHT[i] * (v[i] - MODEL_MEAN[i]) / MODEL_STD[i];
    rows++;
    right += (1 / (1 + std::exp(-sum)) > 0.5) == (label == 1);
  }
  fclose(file);
  printf("model.h: %d of %d practice rows are right\n", right, rows);
  CHECK(rows == 300);
  CHECK(right > rows * 0.85);
}

void testFlow() {
  FlowGuard g;
  uint32_t pulses = 0;
  bool fault = false;
  for (uint32_t t = 0; t < 60000; t += 1000) {          // water moves: 50 pulses per second
    pulses += 50;
    fault = g.update(t, true, pulses);
  }
  CHECK(!fault);
  for (uint32_t t = 60000; t < 72000; t += 1000) fault = g.update(t, true, pulses);   // it stops
  CHECK(fault);
  CHECK(g.update(80000, false, pulses));                // the fault stays
  g.clear();
  CHECK(!g.update(81000, false, pulses));

  FlowGuard dry;                                        // no water from the beginning
  uint32_t foundAt = 0;
  for (uint32_t t = 1000; t < 60000 && !foundAt; t += 1000) {
    if (dry.update(t, true, 0)) foundAt = t;
  }
  CHECK(foundAt >= 20000 && foundAt <= 23000);          // 15 s to start + 5 s to check
}

void testOrders() {
  Orders orders;
  IrrigationController c;
  float soil = 50;                                      // not dry, not wet
  auto pump = [&](uint32_t now) { return c.update(now, orders.soilForRules(now, soil), true, true); };
  CHECK(!pump(1000));                                   // nothing to do
  orders.waterNow(2000, 300000);                        // a person wants 5 minutes
  CHECK(pump(2000));
  CHECK(pump(2000 + 299000));
  CHECK(!pump(2000 + 300000));                          // after 5 minutes it stops
  CHECK(!pump(2000 + 301000));                          // and it stays off
  soil = 20;
  CHECK(!pump(2000 + 302000));                          // dry now, but it must rest
  CHECK(c.reason == REASON_RESTING);
  CHECK(pump(2000 + 300000 + 1800000));                 // the automatic mode works again
  orders.waterNow(2200000, 0);                          // "stop now"
  CHECK(!pump(2200000));

  Orders longest;                                       // 10 minutes is a good run, not a timeout
  IrrigationController d;
  longest.waterNow(500, 600000);
  CHECK(d.update(1000, longest.soilForRules(1000, 50), true, true));
  CHECK(!d.update(601000, longest.soilForRules(601000, 50), true, true));
  CHECK(d.reason == REASON_SOIL_WET);

  Orders noTank;                                        // safety is stronger than an order
  IrrigationController e;
  noTank.waterNow(1000, 300000);
  CHECK(!e.update(1000, noTank.soilForRules(1000, 50), true, false));
  CHECK(e.reason == REASON_TANK_EMPTY);

  Orders rain;
  CHECK(rain.soilForRules(1000, 20) == 20);
  rain.skip(1000, 3600000);
  CHECK(rain.soilForRules(2000, 20) == 100);            // wait for the rain
  CHECK(rain.soilForRules(3601000, 20) == 20);          // one hour later: normal again
  rain.autoMode = false;
  CHECK(rain.soilForRules(5000000, 20) == 100);
  rain.waterNow(5000000, 60000);
  CHECK(rain.soilForRules(5000001, 20) == 0);           // a person can still water
}

int main() {
  testIrrigation();
  testPh();
  testOee();
  testCold();
  testLoads();
  testBattery();
  testAnomaly();
  testGeofence();
  testFeatures();
  testModel();
  testFlow();
  testOrders();
  printf("%d checks passed, %d failed\n", passed, failed);
  return failed ? 1 : 0;
}
