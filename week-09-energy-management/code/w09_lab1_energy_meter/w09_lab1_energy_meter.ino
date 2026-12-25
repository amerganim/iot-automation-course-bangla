// Lab 9.1 - Measure electricity and cost with PZEM-004T v3
//
// !!! DANGER: 220 V can kill you. !!!
// A trained electrician must connect the 220 V side.
// Turn off the main switch first. Use a closed plastic box.
// Never touch the PZEM board when it has power.
//
// Library: "PZEM004Tv30" by Jakub Mandula
// Wiring (signal side only):
//   PZEM 5V -> 3V3 (yes, 3.3 V: this pin feeds only the signal part)
//   GND -> GND, PZEM RX -> GPIO 17, PZEM TX -> GPIO 18
//   No answer? Some meters need 5 V and two resistors, see Lab 9.1.

#include <PZEM004Tv30.h>

const int RX_PIN = 18, TX_PIN = 17;
const float TAKA_PER_UNIT = 12.73;       // write the price from your own bill

PZEM004Tv30 meter(Serial1, RX_PIN, TX_PIN);

void setup() {
  Serial.begin(115200);
}

void loop() {
  float volts = meter.voltage();
  float amps = meter.current();
  float watts = meter.power();
  float units = meter.energy();          // kWh. 1 kWh = 1 unit on your bill
  float powerFactor = meter.pf();

  if (isnan(volts)) {
    Serial.println("No answer from the meter. Is the 220 V side on?");
  } else {
    Serial.printf("%.1f V  %.2f A  %.0f W  PF %.2f  |  %.3f units  %.2f taka",
                  volts, amps, watts, powerFactor, units, units * TAKA_PER_UNIT);
    if (volts < 200) Serial.print("  LOW VOLTAGE");
    if (volts > 245) Serial.print("  HIGH VOLTAGE");
    if (watts > 100 && powerFactor < 0.85) Serial.print("  BAD POWER FACTOR");
    Serial.println();
  }
  delay(2000);
}
