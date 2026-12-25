// Lab 2.3 (B) - ESP-NOW receiver
//
// This board listens. It also counts lost messages.

#include <WiFi.h>
#include <esp_now.h>
#include <esp_wifi.h>

const uint8_t CHANNEL = 1;

struct SensorMessage {                   // the same in sender and receiver
  uint8_t nodeId;
  uint32_t counter;
  float temperature;
};

SensorMessage inbox;                     // the last message
int inboxRssi = 0;
volatile bool newMessage = false;

uint32_t lastCounter = 0;
uint32_t lostMessages = 0;

// This function must be short. It only copies the message.
void onReceive(const esp_now_recv_info_t *info, const uint8_t *data, int length) {
  if (length != sizeof(SensorMessage) || newMessage) return;
  memcpy(&inbox, data, sizeof(inbox));
  inboxRssi = info->rx_ctrl->rssi;
  newMessage = true;
}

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
  esp_now_register_recv_cb(onReceive);
  Serial.println("Listening...");
}

void loop() {
  if (!newMessage) return;

  SensorMessage message = inbox;         // take a copy
  int rssi = inboxRssi;
  newMessage = false;                    // now a new message can come

  if (lastCounter != 0 && message.counter > lastCounter + 1) {
    lostMessages += message.counter - lastCounter - 1;
  }
  lastCounter = message.counter;

  Serial.printf("Node %u  message %lu  %.1f C  signal %d dBm  lost %lu\n",
                message.nodeId, (unsigned long)message.counter,
                message.temperature, rssi, (unsigned long)lostMessages);
}
