// Lab 2.3 (A) - ESP-NOW sender
//
// Two ESP32 boards talk directly. No router. No internet.
// Upload this program to board 1. Upload the receiver to board 2.

#include <WiFi.h>
#include <esp_now.h>
#include <esp_wifi.h>

const uint8_t CHANNEL = 1;               // both boards must use the same channel
const uint8_t NODE_ID = 1;               // give every sender a different number
uint8_t everyone[6] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};

struct SensorMessage {                   // the same in sender and receiver
  uint8_t nodeId;
  uint32_t counter;
  float temperature;
};

SensorMessage message = {NODE_ID, 0, 0.0};

void setup() {
  Serial.begin(115200);
  WiFi.mode(WIFI_STA);
  WiFi.disconnect();
  esp_wifi_set_channel(CHANNEL, WIFI_SECOND_CHAN_NONE);

  if (esp_now_init() != ESP_OK) {
    Serial.println("ESP-NOW did not start. Restarting...");
    delay(2000);
    ESP.restart();
  }

  esp_now_peer_info_t peer = {};
  memcpy(peer.peer_addr, everyone, 6);
  peer.channel = CHANNEL;
  peer.encrypt = false;
  esp_now_add_peer(&peer);
}

void loop() {
  message.counter++;
  message.temperature = 28.0 + random(0, 50) / 10.0;   // practice value

  esp_err_t result = esp_now_send(everyone, (const uint8_t *)&message, sizeof(message));

  Serial.printf("Message %lu: %.1f C  %s\n", (unsigned long)message.counter,
                message.temperature, result == ESP_OK ? "sent" : "ERROR");
  delay(2000);
}
