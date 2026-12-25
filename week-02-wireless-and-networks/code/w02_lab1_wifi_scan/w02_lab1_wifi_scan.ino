// Lab 2.1 - See all Wi-Fi networks and their signal strength
//
// Walk around with your laptop. Find the best place for your device.
// No wiring is needed.

#include <WiFi.h>

const char *signalWord(int rssi) {
  if (rssi >= -55) return "very good";
  if (rssi >= -67) return "good";
  if (rssi >= -75) return "weak";
  return "bad, do not install here";
}

void setup() {
  Serial.begin(115200);
  delay(500);
  WiFi.mode(WIFI_STA);
  WiFi.disconnect();
}

void loop() {
  Serial.println("Searching...");
  int count = WiFi.scanNetworks();

  for (int i = 0; i < count; i++) {
    Serial.printf("%2d) %-24s  %4d dBm  channel %2d  %s\n",
                  i + 1, WiFi.SSID(i).c_str(), (int)WiFi.RSSI(i),
                  (int)WiFi.channel(i), signalWord(WiFi.RSSI(i)));
  }
  if (count <= 0) {
    Serial.println("No network found.");
  }

  WiFi.scanDelete();                    // free the memory
  Serial.println();
  delay(5000);
}
