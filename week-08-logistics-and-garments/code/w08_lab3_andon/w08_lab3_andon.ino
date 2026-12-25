// Lab 8.3 - Andon: call for help from a sewing line
//
// The operator presses a button. The light and buzzer turn on.
// The supervisor comes, solves the problem and presses "solved".
// We measure how long the line waited.
//
// Wiring (all buttons to GND):
//   GPIO 6  = machine problem     GPIO 7 = no material     GPIO 47 = solved
//   GPIO 15 = LED (220 ohm)       GPIO 42 = buzzer

const char *LINE = "line-3";
const int MACHINE_PIN = 6, MATERIAL_PIN = 7, SOLVED_PIN = 47;
const int LED_PIN = 15, BUZZER_PIN = 42;
const unsigned long STEADY_TIME = 30;

struct Button {
  int pin;
  int lastReading = HIGH;
  int state = HIGH;
  unsigned long changedAt = 0;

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

Button machineButton = {MACHINE_PIN};
Button materialButton = {MATERIAL_PIN};
Button solvedButton = {SOLVED_PIN};

const char *problem = nullptr;           // nullptr = no problem now
unsigned long problemStart = 0;
unsigned long totalWaiting = 0;          // seconds, for the whole shift
int problemCount = 0;

void startProblem(const char *name) {
  if (problem != nullptr) return;        // one problem at a time
  problem = name;
  problemStart = millis();
  problemCount++;
  Serial.printf("{\"line\":\"%s\",\"event\":\"call\",\"problem\":\"%s\"}\n", LINE, problem);
}

void finishProblem() {
  if (problem == nullptr) return;
  unsigned long seconds = (millis() - problemStart) / 1000;
  totalWaiting += seconds;
  Serial.printf("{\"line\":\"%s\",\"event\":\"solved\",\"problem\":\"%s\",\"seconds\":%lu}\n",
                LINE, problem, seconds);
  Serial.printf("Today: %d problems, %lu seconds of waiting\n", problemCount, totalWaiting);
  problem = nullptr;
}

void setup() {
  Serial.begin(115200);
  pinMode(MACHINE_PIN, INPUT_PULLUP);
  pinMode(MATERIAL_PIN, INPUT_PULLUP);
  pinMode(SOLVED_PIN, INPUT_PULLUP);
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  Serial.println("Andon is ready.");
}

void loop() {
  if (machineButton.pressed()) startProblem("machine");
  if (materialButton.pressed()) startProblem("material");
  if (solvedButton.pressed()) finishProblem();

  // The light blinks. The buzzer is short, so it does not disturb everybody.
  bool active = problem != nullptr;
  unsigned long time = millis() - problemStart;
  digitalWrite(LED_PIN, active && (time / 300) % 2 == 0 ? HIGH : LOW);
  digitalWrite(BUZZER_PIN, active && time % 5000 < 200 ? HIGH : LOW);
}
