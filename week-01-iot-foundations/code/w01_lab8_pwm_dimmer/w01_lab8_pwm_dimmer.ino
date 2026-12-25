// Lab 1.8 - Control brightness or speed with PWM
//
// PWM turns the pin on and off very fast. More ON time = more power.
// With a MOSFET, the same code controls a DC fan or a DC pump.
//
// Wiring: potentiometer: one side 3V3, other side GND, middle pin -> GPIO 4
//         GPIO 15 -> 220 ohm resistor -> LED (+), LED (-) -> GND

const int KNOB_PIN = 4;
const int LED_PIN = 15;

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
}

void loop() {
  int milliVolts = analogReadMilliVolts(KNOB_PIN);              // 0 to about 3100
  int percent = constrain(map(milliVolts, 0, 3100, 0, 100), 0, 100);
  int duty = map(percent, 0, 100, 0, 255);                      // PWM uses 0 to 255
  analogWrite(LED_PIN, duty);

  Serial.printf("Knob: %4d mV   Power: %3d %%\n", milliVolts, percent);
  delay(100);
}
