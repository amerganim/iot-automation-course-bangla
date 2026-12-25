// Lab 8.1 - Track a garment bundle with RFID
//
// Every bundle has a card. Every work station has a reader.
// When the card touches the reader, we know: bundle X is at station Y.
//
// Library: "MFRC522" by GithubCommunity
// Wiring (RC522 module, 3.3 V only!):
//   3.3V -> 3V3   GND -> GND    SDA(SS) -> GPIO 10   MOSI -> GPIO 11
//   SCK -> GPIO 12   MISO -> GPIO 13   RST -> GPIO 14
//   buzzer (+) -> GPIO 39, buzzer (-) -> GND

#include <SPI.h>
#include <MFRC522.h>

const char *STATION = "sewing-line-3";
const int PIN_SS = 10, PIN_MOSI = 11, PIN_SCK = 12, PIN_MISO = 13, PIN_RST = 14;
const int BUZZER_PIN = 39;
const unsigned long SAME_CARD_TIME = 3000;   // do not read one card again and again

MFRC522 reader(PIN_SS, PIN_RST);
String lastCard;
unsigned long lastCardTime = 0;
unsigned long bundleCount = 0;

String readCardNumber() {
  String number;
  for (byte i = 0; i < reader.uid.size; i++) {
    if (reader.uid.uidByte[i] < 0x10) number += "0";
    number += String(reader.uid.uidByte[i], HEX);
  }
  number.toUpperCase();
  return number;
}

void setup() {
  Serial.begin(115200);
  pinMode(BUZZER_PIN, OUTPUT);
  SPI.begin(PIN_SCK, PIN_MISO, PIN_MOSI, PIN_SS);
  reader.PCD_Init();

  byte version = reader.PCD_ReadRegister(MFRC522::VersionReg);
  if (version == 0x00 || version == 0xFF) {
    Serial.println("RFID reader not found. Check the wires and 3.3 V.");
  } else {
    Serial.println("Ready. Touch a card.");
  }
}

void loop() {
  if (!reader.PICC_IsNewCardPresent() || !reader.PICC_ReadCardSerial()) {
    delay(30);
    return;
  }

  String card = readCardNumber();
  reader.PICC_HaltA();

  if (card == lastCard && millis() - lastCardTime < SAME_CARD_TIME) return;
  lastCard = card;
  lastCardTime = millis();
  bundleCount++;

  digitalWrite(BUZZER_PIN, HIGH);        // tell the worker: OK, I read it
  delay(80);
  digitalWrite(BUZZER_PIN, LOW);

  // This is the message for the server. Send it with MQTT (see Lab 3.1).
  Serial.printf("{\"station\":\"%s\",\"bundle\":\"%s\",\"count\":%lu}\n",
                STATION, card.c_str(), bundleCount);
}
