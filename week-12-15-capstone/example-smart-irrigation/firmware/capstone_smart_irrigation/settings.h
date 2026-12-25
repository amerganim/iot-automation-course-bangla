// Settings of one device. They stay in flash memory, not in the code.
#pragma once
#include <Arduino.h>
#include <Preferences.h>

struct Settings {
  String wifiName, wifiPassword;
  String mqttHost, mqttUser, mqttPassword;
  uint16_t mqttPort = 8883;                       // 8883 = TLS, 1883 = no TLS
  String site = "site1", device = "node01";
  String manifestUrl;                             // for updates. Empty = no updates
  uint32_t sendSeconds = 30;

  bool ready() const { return wifiName.length() > 0 && mqttHost.length() > 0; }

  void load() {
    Preferences box;
    box.begin("settings", true);                  // true = only read
    wifiName = box.getString("wifiName", "");
    wifiPassword = box.getString("wifiPass", "");
    mqttHost = box.getString("mqttHost", "");
    mqttPort = box.getUShort("mqttPort", 8883);
    mqttUser = box.getString("mqttUser", "");
    mqttPassword = box.getString("mqttPass", "");
    site = box.getString("site", "site1");
    device = box.getString("device", "node01");
    manifestUrl = box.getString("manifest", "");
    sendSeconds = box.getUInt("sendSec", 30);
    box.end();
  }

  void save() const {
    Preferences box;
    box.begin("settings", false);
    box.putString("wifiName", wifiName);
    box.putString("wifiPass", wifiPassword);
    box.putString("mqttHost", mqttHost);
    box.putUShort("mqttPort", mqttPort);
    box.putString("mqttUser", mqttUser);
    box.putString("mqttPass", mqttPassword);
    box.putString("site", site);
    box.putString("device", device);
    box.putString("manifest", manifestUrl);
    box.putUInt("sendSec", sendSeconds);
    box.end();
  }
};
