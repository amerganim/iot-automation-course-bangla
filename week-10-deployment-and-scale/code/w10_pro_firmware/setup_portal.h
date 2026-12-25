// A small web page to set up the device with a phone. No laptop is needed.
//
// 1) Hold the setup button and turn on the power.
// 2) Connect your phone to the Wi-Fi "IoT-Setup-xxxx".
// 3) Open http://192.168.4.1 , fill in the form and press Save.
#pragma once
#include <WiFi.h>
#include <WebServer.h>
#include <esp_task_wdt.h>
#include "config.h"
#include "settings.h"

// Topic names may use only letters, numbers, - and _
inline String cleanName(const String &text) {
  String clean;
  for (char c : text) {
    if (isalnum((unsigned char)c) || c == '-' || c == '_') clean += c;
  }
  return clean.length() ? clean : String("unnamed");
}

inline String field(const char *label, const char *name, const String &value, const char *type = "text") {
  return String("<p><label>") + label + "<br><input name='" + name + "' type='" + type +
         "' value='" + value + "'></label></p>";
}

inline void runSetupPortal(Settings &settings) {
  String networkName = "IoT-Setup-" + String((uint16_t)(ESP.getEfuseMac() >> 32), HEX);
  WiFi.mode(WIFI_AP);
  WiFi.softAP(networkName.c_str(), SETUP_PASSWORD);
  Serial.println("Setup page: connect to " + networkName + " and open http://" + WiFi.softAPIP().toString());

  WebServer server(80);

  server.on("/", HTTP_GET, [&]() {
    // Passwords are never shown. An empty password field means: do not change.
    String page = "<!DOCTYPE html><meta name='viewport' content='width=device-width'>"
                  "<style>body{font-family:sans-serif;max-width:420px;margin:20px auto;padding:0 12px}"
                  "input{width:100%;padding:8px;font-size:16px;box-sizing:border-box}"
                  "button{padding:12px 24px;font-size:16px}</style>"
                  "<h2>Device setup</h2><form method='post' action='/save'>";
    page += field("Wi-Fi name", "wifiName", "");
    page += field("Wi-Fi password", "wifiPass", "", "password");
    page += field("MQTT server", "mqttHost", "");
    page += field("MQTT port (8883 = secure)", "mqttPort", String(settings.mqttPort), "number");
    page += field("MQTT user", "mqttUser", "");
    page += field("MQTT password", "mqttPass", "", "password");
    page += field("Site name", "site", cleanName(settings.site));
    page += field("Device name", "device", cleanName(settings.device));
    page += field("Update file address (can be empty)", "manifest", "");
    page += "<button>Save</button></form><p>Empty fields keep the old value.</p>";
    server.send(200, "text/html; charset=utf-8", page);
  });

  bool saved = false;
  server.on("/save", HTTP_POST, [&]() {
    auto take = [&](const char *name, String &target) {
      if (server.arg(name).length() > 0) target = server.arg(name);
    };
    take("wifiName", settings.wifiName);
    take("wifiPass", settings.wifiPassword);
    take("mqttHost", settings.mqttHost);
    take("mqttUser", settings.mqttUser);
    take("mqttPass", settings.mqttPassword);
    take("manifest", settings.manifestUrl);
    if (server.arg("mqttPort").toInt() > 0) settings.mqttPort = server.arg("mqttPort").toInt();
    settings.site = cleanName(server.arg("site"));
    settings.device = cleanName(server.arg("device"));
    settings.save();
    server.send(200, "text/plain", "Saved. The device restarts now.");
    saved = true;
  });

  server.begin();
  unsigned long start = millis();
  while (!saved && millis() - start < SETUP_PAGE_TIME) {
    server.handleClient();
    digitalWrite(LED_PIN, (millis() / 100) % 2 ? HIGH : LOW);   // fast blink = setup
    esp_task_wdt_reset();
    delay(2);
  }
  delay(500);
  ESP.restart();
}
