// Lab 2.4 (A) - LoRa sender. For long distance and small data.
//
// Library: "LoRa" by Sandeep Mistry
// Wiring (SX1278 / Ra-02 module, 3.3 V only!):
//   VCC -> 3V3   GND -> GND    NSS -> GPIO 10   MOSI -> GPIO 11
//   SCK -> GPIO 12   MISO -> GPIO 13   RST -> GPIO 14   DIO0 -> GPIO 21
//
// IMPORTANT: connect the antenna first. No antenna can damage the module.
// Check the legal radio band with BTRC before you use LoRa outside the lab.

#include <SPI.h>
#include <LoRa.h>

const int PIN_CS = 10, PIN_MOSI = 11, PIN_SCK = 12, PIN_MISO = 13;
const int PIN_RST = 14, PIN_DIO0 = 21;
const long FREQUENCY = 433E6;            // must match your module
const int NODE_ID = 1;

unsigned long counter = 0;

void setup() {
  Serial.begin(115200);
  SPI.begin(PIN_SCK, PIN_MISO, PIN_MOSI, PIN_CS);
  LoRa.setPins(PIN_CS, PIN_RST, PIN_DIO0);

  while (!LoRa.begin(FREQUENCY)) {
    Serial.println("LoRa module not found. Check the wires.");
    delay(2000);
  }
  LoRa.setSpreadingFactor(9);            // 7 = fast and short, 12 = slow and far
  LoRa.setTxPower(10);                   // low power is enough for the lab
  LoRa.enableCrc();                      // throw away broken messages
  Serial.println("LoRa sender is ready.");
}

void loop() {
  counter++;
  float soil = 30.0 + random(0, 300) / 10.0;           // practice value

  // Small text. LoRa is slow, so every letter costs time.
  String text = String(NODE_ID) + "," + String(counter) + "," + String(soil, 1);

  unsigned long start = millis();
  LoRa.beginPacket();
  LoRa.print(text);
  LoRa.endPacket();                      // waits until the message is gone

  Serial.printf("Sent \"%s\" in %lu ms\n", text.c_str(), millis() - start);
  delay(10000);
}
