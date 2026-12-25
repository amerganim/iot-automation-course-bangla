// Lab 1.2 - Read a digital sensor (button, door switch, float switch)
//
// Every press changes the LED and adds 1 to the counter.
//
// Wiring: button between GPIO 6 and GND
//         GPIO 15 -> 220 ohm resistor -> LED (+), LED (-) -> GND

const int BUTTON_PIN = 6;
const int LED_PIN = 15;
const unsigned long DEBOUNCE_TIME = 30;  // ms. A button shakes for some ms.

int lastReading = HIGH;
int stableState = HIGH;                  // the state that we trust
unsigned long lastChange = 0;
unsigned long pressCount = 0;
bool ledOn = false;

void setup() {
  Serial.begin(115200);
  pinMode(BUTTON_PIN, INPUT_PULLUP);     // not pressed = HIGH, pressed = LOW
  pinMode(LED_PIN, OUTPUT);
  Serial.println("Press the button.");
}

void loop() {
  unsigned long now = millis();
  int reading = digitalRead(BUTTON_PIN);

  if (reading != lastReading) {          // something changed: start the timer
    lastReading = reading;
    lastChange = now;
  }

  // The reading did not change for 30 ms. Now we can trust it.
  if (now - lastChange >= DEBOUNCE_TIME && reading != stableState) {
    stableState = reading;

    if (stableState == LOW) {            // LOW = pressed
      pressCount++;
      ledOn = !ledOn;
      digitalWrite(LED_PIN, ledOn ? HIGH : LOW);
      Serial.print("Press number ");
      Serial.println(pressCount);
    }
  }
}
