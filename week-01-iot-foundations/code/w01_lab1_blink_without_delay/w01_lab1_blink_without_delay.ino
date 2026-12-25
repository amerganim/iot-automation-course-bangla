// Lab 1.1 - Do two jobs at the same time (no delay)
//
// Job 1: blink the LED every 0.5 second
// Job 2: print the running time every 2 seconds
//
// Wiring: GPIO 15 -> 220 ohm resistor -> LED (+), LED (-) -> GND

const int LED_PIN = 15;
const unsigned long BLINK_TIME = 500;    // milliseconds
const unsigned long PRINT_TIME = 2000;   // milliseconds

unsigned long lastBlink = 0;
unsigned long lastPrint = 0;
bool ledOn = false;

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
}

void loop() {
  unsigned long now = millis();          // time since the board started

  // Job 1
  if (now - lastBlink >= BLINK_TIME) {
    lastBlink = now;
    ledOn = !ledOn;                      // change ON to OFF, OFF to ON
    digitalWrite(LED_PIN, ledOn ? HIGH : LOW);
  }

  // Job 2
  if (now - lastPrint >= PRINT_TIME) {
    lastPrint = now;
    Serial.print("Running for ");
    Serial.print(now / 1000);
    Serial.println(" seconds");
  }
}
