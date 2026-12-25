// Lab 4.3 - Safe update over the internet (OTA)
//
// Steps:
//   1) Read manifest.json from the server (HTTPS).
//   2) Is the version newer than mine? If not, stop.
//   3) Download the new program into the second half of the flash.
//   4) Check the SHA-256. If it is wrong, throw the file away.
//   5) Restart with the new program.
//
// Library: "ArduinoJson"
// Tools > Partition Scheme: choose one with OTA (the default is OK).

#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <Update.h>
#include <SHA2Builder.h>
#include <ArduinoJson.h>
#include "secrets.h"

const char *MY_VERSION = "1.0.0";        // change this in every new program
const unsigned long CHECK_TIME = 60000;  // demo: 1 minute. Real life: 1 day.
unsigned long lastCheck = 0;

// "1.0.10" is newer than "1.0.9"
bool isNewer(const char *candidate, const char *current) {
  int a[3] = {0, 0, 0}, b[3] = {0, 0, 0};
  sscanf(candidate, "%d.%d.%d", &a[0], &a[1], &a[2]);
  sscanf(current, "%d.%d.%d", &b[0], &b[1], &b[2]);
  for (int i = 0; i < 3; i++) {
    if (a[i] != b[i]) return a[i] > b[i];
  }
  return false;
}

bool install(const String &url, const String &expectedHash) {
  WiFiClientSecure client;
  client.useBuiltinCACertBundle();
  HTTPClient http;
  http.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS);
  http.begin(client, url);

  int code = http.GET();
  int size = http.getSize();
  if (code != 200 || size <= 0) {
    Serial.printf("Download failed. Code %d, size %d\n", code, size);
    http.end();
    return false;
  }
  if (!Update.begin(size)) {
    Serial.println("Not enough space for the new program.");
    http.end();
    return false;
  }

  SHA256Builder sha256;
  sha256.begin();
  auto *stream = http.getStreamPtr();
  static uint8_t buffer[1024];
  int done = 0;
  unsigned long lastData = millis();

  while (done < size) {
    size_t ready = stream->available();
    if (ready == 0) {
      if (millis() - lastData > 15000) {
        Serial.println("The internet stopped. I keep the old program.");
        Update.abort();
        http.end();
        return false;
      }
      delay(5);
      continue;
    }
    size_t count = stream->readBytes(buffer, min(ready, sizeof(buffer)));
    if (Update.write(buffer, count) != count) {
      Serial.println("Flash write error. I keep the old program.");
      Update.abort();
      http.end();
      return false;
    }
    sha256.add(buffer, count);
    done += count;
    lastData = millis();
  }
  http.end();

  sha256.calculate();
  if (!sha256.toString().equalsIgnoreCase(expectedHash)) {
    Serial.println("Wrong SHA-256! The file is broken or fake. I keep the old program.");
    Update.abort();
    return false;
  }
  return Update.end(true);
}

void checkForUpdate() {
  WiFiClientSecure client;
  client.useBuiltinCACertBundle();
  HTTPClient http;
  http.begin(client, MANIFEST_URL);
  int code = http.GET();
  String text = http.getString();
  http.end();
  if (code != 200) {
    Serial.printf("Cannot read the manifest. Code %d\n", code);
    return;
  }

  JsonDocument manifest;
  if (deserializeJson(manifest, text)) {
    Serial.println("The manifest is not good JSON.");
    return;
  }
  const char *version = manifest["version"] | "0.0.0";
  Serial.printf("My version: %s   Server version: %s\n", MY_VERSION, version);
  if (!isNewer(version, MY_VERSION)) {
    Serial.println("I am up to date.");
    return;
  }

  if (install(manifest["url"].as<String>(), manifest["sha256"].as<String>())) {
    Serial.println("New program is ready. Restarting...");
    delay(1000);
    ESP.restart();
  }
}

void setup() {
  Serial.begin(115200);
  delay(500);
  Serial.printf("Program version %s\n", MY_VERSION);

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_NAME, WIFI_PASSWORD);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  configTime(6 * 3600, 0, "pool.ntp.org", "time.google.com");
  while (time(nullptr) < 1700000000) delay(500);
  Serial.println("\nReady.");
}

void loop() {
  if (lastCheck == 0 || millis() - lastCheck >= CHECK_TIME) {
    lastCheck = millis();
    checkForUpdate();
  }
}
