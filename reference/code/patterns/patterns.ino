// Six program patterns that you need in every professional device.
// The page reference/README.md explains them.
//
// Wiring: pump relay -> GPIO 40, button -> GPIO 6 and GND,
//         4-20 mA sensor with 120 ohm -> GPIO 5

const int PUMP_PIN = 40;
const int BUTTON_PIN = 6;
const int PRESSURE_PIN = 5;

// Many relay modules turn on with LOW. Then change these two lines.
const int PUMP_ON = HIGH;
const int PUMP_OFF = LOW;

unsigned long lastSend = 0;
unsigned long lastChange = 0;
int lastReading = HIGH;
int trusted = HIGH;
bool pumpOn = false;

// Pattern 4: two limits. Between them nothing changes.
bool pumpNeeded(float soil) {
  if (soil < 35) return true;      // dry: start
  if (soil > 60) return false;     // wet: stop
  return pumpOn;                   // in the middle: stay as you are
}

// Pattern 5: never believe a broken sensor.
bool readPressure(float &bar) {
  float mA = analogReadMilliVolts(PRESSURE_PIN) / 120.0;
  if (mA < 3.6 || mA > 21.0) return false;   // broken wire or short circuit
  bar = (mA - 4) / 16 * 10;                  // the sensor goes from 0 to 10 bar
  return true;
}

// Pattern 6: an average makes a jumping value quiet.
float averageMilliVolts(int pin) {
  long sum = 0;
  for (int i = 0; i < 50; i++) sum += analogReadMilliVolts(pin);
  return sum / 50.0;
}

void setup() {
  // Pattern 1: safe start. Output first, then OFF at once.
  // The ESP32 ignores digitalWrite before pinMode.
  pinMode(PUMP_PIN, OUTPUT);
  digitalWrite(PUMP_PIN, PUMP_OFF);

  Serial.begin(115200);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
}

void loop() {
  unsigned long now = millis();

  // Pattern 2: a job every 2 seconds, without delay().
  if (now - lastSend >= 2000) {
    lastSend = now;
    float bar;
    if (readPressure(bar)) Serial.printf("Pressure: %.2f bar\n", bar);
    else Serial.println("FAULT: pressure sensor");
  }

  // Pattern 3: trust a button only after 30 ms.
  int reading = digitalRead(BUTTON_PIN);
  if (reading != lastReading) {
    lastReading = reading;
    lastChange = now;
  }
  if (now - lastChange >= 30 && reading != trusted) {
    trusted = reading;
    if (trusted == LOW) Serial.println("Pressed one time");
  }

  float soil = averageMilliVolts(4) / 30;    // practice value, 0 to 100
  pumpOn = pumpNeeded(soil);
  digitalWrite(PUMP_PIN, pumpOn ? PUMP_ON : PUMP_OFF);
}
