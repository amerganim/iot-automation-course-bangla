// Lab 7.2 - Give your data to a PLC, HMI or SCADA (Modbus TCP)
//
// The ESP32 becomes a small Modbus TCP server.
// SCADA software can read its registers over the network.
//
// Library: "modbus-esp8266" by Andre Sarmento Barbosa, Alexander Emelianov
//          (the name says ESP8266, but it works on ESP32 too)
//
// Test from your PC:  python tools/modbus_tcp_read.py 192.168.0.120
//
// Registers:  0 = temperature x 10    1 = pieces    2 = running (0 or 1)
//             10 = speed order. SCADA can write it.

#include <WiFi.h>
#include <ModbusIP_ESP8266.h>
#include "secrets.h"

const int REG_TEMPERATURE = 0;
const int REG_PIECES = 1;
const int REG_RUNNING = 2;
const int REG_SPEED_ORDER = 10;

ModbusIP modbus;
unsigned long lastUpdate = 0;
uint16_t pieces = 0;

void setup() {
  Serial.begin(115200);
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_NAME, WIFI_PASSWORD);
  Serial.print("Connecting");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();
  Serial.println("Modbus TCP server: " + WiFi.localIP().toString() + " port 502");

  modbus.server();
  modbus.addHreg(REG_TEMPERATURE, 0);
  modbus.addHreg(REG_PIECES, 0);
  modbus.addHreg(REG_RUNNING, 1);
  modbus.addHreg(REG_SPEED_ORDER, 50);
}

void loop() {
  modbus.task();                         // answer the questions of SCADA

  if (millis() - lastUpdate >= 1000) {
    lastUpdate = millis();
    pieces++;                            // practice value
    float temperature = 45.0 + random(0, 30) / 10.0;

    modbus.Hreg(REG_TEMPERATURE, (uint16_t)(temperature * 10));
    modbus.Hreg(REG_PIECES, pieces);

    Serial.printf("temperature %.1f  pieces %u  speed order from SCADA: %u %%\n",
                  temperature, pieces, modbus.Hreg(REG_SPEED_ORDER));
  }
}
