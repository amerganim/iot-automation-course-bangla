// Lab 4.2 - Sign a message (HMAC-SHA256)
//
// A signature proves two things:
//   1) The message came from my device. (Only my device knows the key.)
//   2) Nobody changed the message.
//
// No wiring and no extra library. Needs ESP32 core 3.3.13 or newer.
// Check the result on your PC with tools/check_signature.py

#include <SHA2Builder.h>
#include <HMACBuilder.h>

const char *DEVICE_KEY = "practice-key-change-me";   // a real key must be secret

String sign(const String &message) {
  SHA256Builder sha256;
  HMACBuilder hmac(&sha256);
  hmac.setKey(DEVICE_KEY);
  hmac.begin();
  hmac.add(message);
  hmac.calculate();
  return hmac.toString();
}

// Compare all letters every time. Then an attacker cannot learn from the speed.
bool sameText(const String &a, const String &b) {
  if (a.length() != b.length()) return false;
  uint8_t difference = 0;
  for (size_t i = 0; i < a.length(); i++) {
    difference |= a[i] ^ b[i];
  }
  return difference == 0;
}

uint32_t lastCounter = 0;                // the receiver remembers this number

// The receiver uses this function.
bool acceptMessage(const String &message, const String &signature) {
  if (!sameText(sign(message), signature)) {
    Serial.println("   REFUSED: wrong signature");
    return false;
  }
  uint32_t counter = message.toInt();    // the message starts with the counter
  if (counter <= lastCounter) {
    Serial.println("   REFUSED: old message. Somebody is repeating it.");
    return false;
  }
  lastCounter = counter;
  Serial.println("   ACCEPTED");
  return true;
}

void setup() {
  Serial.begin(115200);
  delay(1000);

  String message = "1;pump=on";
  String signature = sign(message);
  Serial.println("Message:   " + message);
  Serial.println("Signature: " + signature);

  Serial.println("\n1) The real message");
  acceptMessage(message, signature);

  Serial.println("2) An attacker changes the message");
  acceptMessage("2;pump=off", signature);

  Serial.println("3) An attacker sends the old message again");
  acceptMessage(message, signature);

  Serial.println("4) A new real message");
  String next = "2;pump=off";
  acceptMessage(next, sign(next));
}

void loop() {}
