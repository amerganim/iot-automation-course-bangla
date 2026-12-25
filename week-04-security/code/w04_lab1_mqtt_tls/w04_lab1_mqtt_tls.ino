// Lab 4.1 - Encrypted MQTT with TLS
//
// Port 1883 = open message. Anybody in the middle can read it.
// Port 8883 = locked message (TLS). Only the server can read it.
//
// Library: "PubSubClient". Needs ESP32 core 3.3.13 or newer.

#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <PubSubClient.h>
#include "secrets.h"

WiFiClientSecure net;                    // "Secure" = with TLS
PubSubClient mqtt(net);

String deviceId;
String topic;
unsigned long lastSend = 0;
unsigned long lastTry = 0;

void setClock() {
  configTime(6 * 3600, 0, "pool.ntp.org", "time.google.com");
  Serial.print("Getting the time");
  while (time(nullptr) < 1700000000) {   // a certificate has an end date
    delay(500);
    Serial.print(".");
  }
  Serial.println(" OK");
}

void setup() {
  Serial.begin(115200);

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_NAME, WIFI_PASSWORD);
  Serial.print("Connecting to Wi-Fi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println(" connected");
  setClock();

  // Trust the same certificate companies that a web browser trusts.
  net.useBuiltinCACertBundle();
  // If your company server has its own certificate, use this line instead:
  // net.setCACert(MY_COMPANY_CERTIFICATE);
  // Never use net.setInsecure() in a real product. It accepts a fake server.

  deviceId = "bdiot-" + String((uint32_t)(ESP.getEfuseMac() >> 16), HEX);
  topic = "bdiot/" + deviceId + "/secure";
  mqtt.setServer(MQTT_HOST, 8883);
}

void loop() {
  if (!mqtt.connected()) {
    if (lastTry == 0 || millis() - lastTry >= 5000) {
      lastTry = millis();
      Serial.print("Opening a locked connection... ");
      const char *user = strlen(MQTT_USER) > 0 ? MQTT_USER : nullptr;
      const char *password = strlen(MQTT_PASSWORD) > 0 ? MQTT_PASSWORD : nullptr;

      if (mqtt.connect(deviceId.c_str(), user, password)) {
        Serial.println("OK. The server certificate is good.");
      } else {
        char reason[120] = "";
        net.lastError(reason, sizeof(reason));
        Serial.printf("failed. MQTT code %d. TLS: %s\n", mqtt.state(), reason);
      }
    }
    return;
  }
  mqtt.loop();

  if (lastSend == 0 || millis() - lastSend >= 10000) {
    lastSend = millis();
    String message = "{\"uptime\":" + String(millis() / 1000) + "}";
    mqtt.publish(topic.c_str(), message.c_str());
    Serial.println("Sent (locked): " + message);
  }
}
