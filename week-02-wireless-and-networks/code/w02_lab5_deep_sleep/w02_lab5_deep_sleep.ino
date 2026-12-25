// Lab 2.5 - Deep sleep. Make a battery last for months.
//
// The board wakes up, works for a short time, then sleeps again.
// After deep sleep the program starts from setup() again.
// No wiring is needed.

#include <esp_sleep.h>

const uint64_t SLEEP_SECONDS = 30;       // for a farm, use 900 (15 minutes)

RTC_DATA_ATTR int wakeCount = 0;         // this value stays during deep sleep

void setup() {
  Serial.begin(115200);
  delay(300);
  wakeCount++;

  Serial.printf("\nWake number %d\n", wakeCount);
  Serial.println("1) Read the sensor");
  Serial.println("2) Send the data");

  Serial.printf("I was awake for %lu ms. Good night for %llu seconds.\n",
                millis(), (unsigned long long)SLEEP_SECONDS);
  Serial.flush();                        // wait until all text is sent

  esp_sleep_enable_timer_wakeup(SLEEP_SECONDS * 1000000ULL);  // microseconds
  esp_deep_sleep_start();                // the program stops here
}

void loop() {
  // Never runs.
}
