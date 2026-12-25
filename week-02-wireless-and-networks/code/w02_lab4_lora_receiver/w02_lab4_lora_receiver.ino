// Lab 2.4 (B) - LoRa receiver
//
// Use the same wiring as the sender.

#include <SPI.h>
#include <LoRa.h>

const int PIN_CS = 10, PIN_MOSI = 11, PIN_SCK = 12, PIN_MISO = 13;
const int PIN_RST = 14, PIN_DIO0 = 21;
const long FREQUENCY = 433E6;            // the same as the sender

void setup() {
  Serial.begin(115200);
  SPI.begin(PIN_SCK, PIN_MISO, PIN_MOSI, PIN_CS);
  LoRa.setPins(PIN_CS, PIN_RST, PIN_DIO0);

  while (!LoRa.begin(FREQUENCY)) {
    Serial.println("LoRa module not found. Check the wires.");
    delay(2000);
  }
  LoRa.setSpreadingFactor(9);            // the same as the sender
  LoRa.enableCrc();
  Serial.println("LoRa receiver is ready.");
}

void loop() {
  if (LoRa.parsePacket() == 0) return;   // no message yet

  String text;
  while (LoRa.available()) {
    text += (char)LoRa.read();
  }

  int node = 0;
  unsigned long counter = 0;
  float soil = 0;
  if (sscanf(text.c_str(), "%d,%lu,%f", &node, &counter, &soil) != 3) {
    Serial.println("Unknown message: " + text);
    return;
  }

  Serial.printf("Node %d  message %lu  soil %.1f %%  RSSI %d dBm  SNR %.1f dB\n",
                node, counter, soil, LoRa.packetRssi(), LoRa.packetSnr());
}
