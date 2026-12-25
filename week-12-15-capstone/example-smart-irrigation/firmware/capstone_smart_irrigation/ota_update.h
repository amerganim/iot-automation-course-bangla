// Safe update over the internet. See Lab 4.3 for the simple version.
#pragma once
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <Update.h>
#include <SHA2Builder.h>
#include <ArduinoJson.h>
#include <esp_task_wdt.h>
#include "config.h"

inline bool isNewer(const char *candidate, const char *current) {
  int a[3] = {0, 0, 0}, b[3] = {0, 0, 0};
  sscanf(candidate, "%d.%d.%d", &a[0], &a[1], &a[2]);
  sscanf(current, "%d.%d.%d", &b[0], &b[1], &b[2]);
  for (int i = 0; i < 3; i++) {
    if (a[i] != b[i]) return a[i] > b[i];
  }
  return false;
}

// Returns true when a new program is ready. Then you must restart.
inline bool updateFromManifest(const String &manifestUrl) {
  WiFiClientSecure client;
  client.useBuiltinCACertBundle();
  HTTPClient http;
  http.setTimeout(15000);

  http.begin(client, manifestUrl);
  int code = http.GET();
  String text = http.getString();
  http.end();

  JsonDocument manifest;
  if (code != 200 || deserializeJson(manifest, text)) return false;
  if (!isNewer(manifest["version"] | "0.0.0", FIRMWARE_VERSION)) return false;

  http.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS);
  http.begin(client, manifest["url"].as<String>());
  code = http.GET();
  int size = http.getSize();
  if (code != 200 || size <= 0 || !Update.begin(size)) {
    http.end();
    return false;
  }

  SHA256Builder sha256;
  sha256.begin();
  auto *stream = http.getStreamPtr();
  static uint8_t buffer[1024];
  int done = 0;
  unsigned long lastData = millis();
  bool ok = true;

  while (ok && done < size) {
    esp_task_wdt_reset();
    size_t ready = stream->available();
    if (ready == 0) {
      ok = millis() - lastData < 15000;
      delay(5);
      continue;
    }
    size_t count = stream->readBytes(buffer, min(ready, sizeof(buffer)));
    ok = Update.write(buffer, count) == count;
    sha256.add(buffer, count);
    done += count;
    lastData = millis();
  }
  http.end();

  sha256.calculate();
  if (!ok || !sha256.toString().equalsIgnoreCase(manifest["sha256"].as<String>())) {
    Update.abort();                               // keep the old program
    return false;
  }
  return Update.end(true);
}
