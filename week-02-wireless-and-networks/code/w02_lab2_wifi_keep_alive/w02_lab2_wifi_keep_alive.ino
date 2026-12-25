// Lab 2.2 - Wi-Fi that repairs itself
//
// A beginner program stops when Wi-Fi is lost.
// A professional program keeps working and connects again.
//
// Test: turn off your router. The LED must still blink.
//       Turn the router on. The board must connect again.
//
// Wiring: GPIO 15 -> 220 ohm resistor -> LED (+), LED (-) -> GND

#include <WiFi.h>
#include "secrets.h"

const int LED_PIN = 15;

unsigned long lastBlink = 0;
unsigned long lastReport = 0;
unsigned long lastTry = 0;
unsigned long waitTime = 5000;           // first wait: 5 seconds
const unsigned long MAX_WAIT = 60000;    // longest wait: 60 seconds
bool ledOn = false;
bool wasConnected = false;

void keepWiFiAlive() {
  if (WiFi.status() == WL_CONNECTED) {
    if (!wasConnected) {
      wasConnected = true;
      waitTime = 5000;
      Serial.println("Wi-Fi connected.");
      Serial.println("  My IP address: " + WiFi.localIP().toString());
      Serial.println("  Router (gateway): " + WiFi.gatewayIP().toString());
      Serial.println("  DNS server: " + WiFi.dnsIP().toString());
    }
    return;
  }

  if (wasConnected) {
    wasConnected = false;
    Serial.println("Wi-Fi lost. The main work continues.");
  }

  if (lastTry == 0 || millis() - lastTry >= waitTime) {
    if (lastTry != 0) {
      waitTime = min(waitTime * 2, MAX_WAIT);   // wait longer every time
    }
    lastTry = millis();
    Serial.printf("Trying Wi-Fi. Next try after %lu seconds.\n", waitTime / 1000);
    WiFi.disconnect();
    WiFi.begin(WIFI_NAME, WIFI_PASSWORD);
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  WiFi.mode(WIFI_STA);
}

void loop() {
  keepWiFiAlive();

  // The main work. It never waits for Wi-Fi.
  if (millis() - lastBlink >= 500) {
    lastBlink = millis();
    ledOn = !ledOn;
    digitalWrite(LED_PIN, ledOn ? HIGH : LOW);
  }

  if (WiFi.status() == WL_CONNECTED && millis() - lastReport >= 5000) {
    lastReport = millis();
    Serial.printf("Signal: %d dBm\n", (int)WiFi.RSSI());
  }
}
