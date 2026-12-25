// Lab 0.1 - Blink an LED
//
// Board  : ESP32S3 Dev Module
// Wiring : GPIO 15 -> 220 ohm resistor -> LED long leg (+)
//          LED short leg (-) -> GND

const int LED_PIN = 15;

void setup() {
  pinMode(LED_PIN, OUTPUT);     // GPIO 15 will send voltage out
}

void loop() {
  digitalWrite(LED_PIN, HIGH);  // LED on
  delay(500);                   // wait 500 ms = half a second
  digitalWrite(LED_PIN, LOW);   // LED off
  delay(500);
}
