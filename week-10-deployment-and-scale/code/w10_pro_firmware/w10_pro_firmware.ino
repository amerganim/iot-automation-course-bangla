// Week 10 - Professional firmware template
//
// What a real product needs:
//   [x] setup with a phone (no password in the code)
//   [x] secure MQTT (TLS) with "online / offline" status
//   [x] no data loss (flash memory + QoS 1)
//   [x] control works without internet (its own task)
//   [x] watchdog: restarts if the program hangs
//   [x] safe update over the internet, and it goes back if the new one is bad
//   [x] health report: version, signal, memory, restart reason
//
// For a new project, change only my_project.h
//
// Libraries: "ArduinoMqttClient" by Arduino, "ArduinoJson"
// Tools > Flash Size: 8MB or 16MB (see your board)
// Tools > Partition Scheme: "8M with spiffs (3MB APP/1.5MB SPIFFS)"
// Needs ESP32 core 3.3.13 or newer.

#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <ArduinoMqttClient.h>
#include <ArduinoJson.h>
#include <esp_task_wdt.h>
#include <esp_ota_ops.h>
#include "config.h"
#include "settings.h"
#include "setup_portal.h"
#include "offline_queue.h"
#include "ota_update.h"
#include "my_project.h"

Settings settings;
OfflineQueue queue;
WiFiClient plainNet;
WiFiClientSecure secureNet;
MqttClient mqtt(plainNet);
SemaphoreHandle_t projectLock;           // two tasks must not touch the project together

String base;                             // iot/<site>/<device>
unsigned long lastSend = 0;
unsigned long lastHealth = 0;
unsigned long lastTry = 0;
unsigned long lastWifiOk = 0;
unsigned long retryWait = 5000;
bool updateWanted = false;
bool newProgramOnTrial = false;

// After an update, do not trust the new program at once. We test it first.
extern "C" bool verifyRollbackLater() { return true; }

const char *restartReason() {
  switch (esp_reset_reason()) {
    case ESP_RST_POWERON:  return "power on";
    case ESP_RST_SW:       return "normal restart";
    case ESP_RST_PANIC:    return "program crash";
    case ESP_RST_INT_WDT:
    case ESP_RST_TASK_WDT:
    case ESP_RST_WDT:      return "watchdog";
    case ESP_RST_BROWNOUT: return "low voltage";
    default:               return "other";
  }
}

// ---------- control: works also without internet ----------
void controlTask(void *) {
  esp_task_wdt_add(NULL);
  for (;;) {
    if (xSemaphoreTake(projectLock, pdMS_TO_TICKS(1000)) == pdTRUE) {
      runControl();
      xSemaphoreGive(projectLock);
    }
    esp_task_wdt_reset();
    vTaskDelay(pdMS_TO_TICKS(100));
  }
}

// ---------- messages ----------
// Returns true only when the broker says "I have it" (QoS 1).
bool publish(const String &topic, const String &text, bool retained = false) {
  mqtt.beginMessage(topic, (unsigned long)text.length(), retained, 1);
  mqtt.print(text);
  return mqtt.endMessage() == 1;
}

void saveValues() {
  if (time(nullptr) < 1700000000) return;          // we do not know the time yet
  JsonDocument message;
  xSemaphoreTake(projectLock, portMAX_DELAY);
  readValues(message);
  xSemaphoreGive(projectLock);
  message["ts"] = (long)time(nullptr);
  String text;
  serializeJson(message, text);
  if (!queue.push(text)) Serial.println("Flash memory is full!");
}

void sendHealth() {
  JsonDocument message;
  message["version"] = FIRMWARE_VERSION;
  message["uptime"] = millis() / 1000;
  message["rssi"] = WiFi.RSSI();
  message["free_memory"] = ESP.getFreeHeap();
  message["waiting"] = queue.waiting();
  message["restart_reason"] = restartReason();
  String text;
  serializeJson(message, text);
  publish(base + "/health", text);
}

void onMessage(int size) {
  String text = mqtt.readString();
  JsonDocument command;
  if (deserializeJson(command, text)) return;      // not JSON: ignore it
  Serial.println("Order: " + text);

  if (command["update"] == 1) updateWanted = true;
  if (command["restart"] == 1) ESP.restart();
  if (command["send_seconds"].is<unsigned int>()) {
    settings.sendSeconds = constrain(command["send_seconds"].as<unsigned int>(), 5u, 3600u);
    settings.save();
  }
  xSemaphoreTake(projectLock, portMAX_DELAY);
  handleCommand(command);
  xSemaphoreGive(projectLock);
}

// ---------- connection ----------
void keepConnected() {
  if (WiFi.status() != WL_CONNECTED) {
    if (millis() - lastWifiOk > 60000) {           // no Wi-Fi for 1 minute: start again
      lastWifiOk = millis();
      WiFi.disconnect();
      WiFi.begin(settings.wifiName.c_str(), settings.wifiPassword.c_str());
    }
    return;
  }
  lastWifiOk = millis();
  if (mqtt.connected()) return;

  // A certificate has an end date. So we must know the time before TLS.
  if (settings.mqttPort == 8883 && time(nullptr) < 1700000000) return;
  if (lastTry != 0 && millis() - lastTry < retryWait) return;
  lastTry = millis();

  mqtt.beginWill(base + "/status", 7, true, 1);    // 7 = length of "offline"
  mqtt.print("offline");
  mqtt.endWill();

  Serial.print("Connecting to the server... ");
  if (!mqtt.connect(settings.mqttHost.c_str(), settings.mqttPort)) {
    retryWait = min(retryWait * 2, 120000UL);      // 1000 devices must not call together
    retryWait += random(0, 2000);
    Serial.printf("failed (%d). Next try after %lu s\n", mqtt.connectError(), retryWait / 1000);
    return;
  }
  Serial.println("OK");
  retryWait = 5000;
  publish(base + "/status", "online", true);
  mqtt.subscribe(base + "/cmd", 1);
  sendHealth();

  if (newProgramOnTrial) {                         // it can reach the server: it is good
    esp_ota_mark_app_valid_cancel_rollback();
    newProgramOnTrial = false;
    Serial.println("The new program is accepted.");
  }
}

void checkTrial() {
  // The new program could not connect for 10 minutes. Go back to the old one.
  if (newProgramOnTrial && millis() > 600000UL) {
    Serial.println("The new program is bad. Going back.");
    esp_ota_mark_app_invalid_rollback_and_reboot();
  }
}

void showStatus() {
  bool on = mqtt.connected() ? true : (millis() / 1000) % 2;   // slow blink = no server
  digitalWrite(LED_PIN, on ? HIGH : LOW);
}

// ---------- start ----------
void setup() {
  startProject();                                  // outputs go to the safe state first
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  pinMode(SETUP_BUTTON_PIN, INPUT_PULLUP);
  delay(300);
  Serial.printf("\nVersion %s. Restart reason: %s\n", FIRMWARE_VERSION, restartReason());

  esp_task_wdt_config_t watchdog = {};
  watchdog.timeout_ms = WATCHDOG_TIME;
  watchdog.trigger_panic = true;
  if (esp_task_wdt_reconfigure(&watchdog) != ESP_OK) esp_task_wdt_init(&watchdog);
  esp_task_wdt_add(NULL);

  esp_ota_img_states_t state;
  if (esp_ota_get_state_partition(esp_ota_get_running_partition(), &state) == ESP_OK) {
    newProgramOnTrial = state == ESP_OTA_IMG_PENDING_VERIFY;
  }

  projectLock = xSemaphoreCreateMutex();
  xTaskCreatePinnedToCore(controlTask, "control", 6144, NULL, 2, NULL, 1);

  settings.load();
  if (!settings.ready() || digitalRead(SETUP_BUTTON_PIN) == LOW) {
    runSetupPortal(settings);                      // it restarts the board at the end
  }

  if (!queue.begin()) Serial.println("Flash memory problem!");
  base = "iot/" + settings.site + "/" + settings.device;

  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(true);
  WiFi.begin(settings.wifiName.c_str(), settings.wifiPassword.c_str());
  configTime(0, 0, "pool.ntp.org", "time.google.com");

  if (settings.mqttPort == 8883) {
    secureNet.useBuiltinCACertBundle();
    secureNet.setHandshakeTimeout(15);             // seconds
    mqtt.setClient(secureNet);
  }
  mqtt.setId(settings.site + "-" + settings.device);
  mqtt.setUsernamePassword(settings.mqttUser, settings.mqttPassword);
  mqtt.setConnectionTimeout(10000);
  mqtt.onMessage(onMessage);
}

void loop() {
  esp_task_wdt_reset();                            // tell the watchdog: I am alive
  keepConnected();
  checkTrial();
  showStatus();

  if (lastSend == 0 || millis() - lastSend >= settings.sendSeconds * 1000UL) {
    lastSend = millis();
    saveValues();
  }

  if (mqtt.connected()) {
    mqtt.poll();
    queue.sendOld(10, [](const String &text) { return publish(base + "/history", text); });

    if (millis() - lastHealth >= HEALTH_TIME) {
      lastHealth = millis();
      sendHealth();
    }
    if (updateWanted) {
      updateWanted = false;
      if (settings.manifestUrl.length() > 0 && updateFromManifest(settings.manifestUrl)) {
        publish(base + "/status", "updating", true);
        delay(500);
        ESP.restart();
      }
    }
  }
  delay(5);
}
