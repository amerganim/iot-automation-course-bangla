// Lab 6.4 - pH control for hydroponics
//
// Reads pH with Modbus RTU. Adds a small dose of acid or base.
//
// Library: "ModbusMaster"
// Wiring : RS-485 module like Lab 2.6 (TX 17, RX 18, DE+RE 16)
//          acid pump relay -> GPIO 41, base pump relay -> GPIO 42
//          unlock button between GPIO 6 and GND
//
// No sensor? Set USB_PRACTICE to 1 and run tools/modbus_slave_sim.py
// (see Lab 2.6). Type "0 480" there to make pH 4.80.
//
// DANGER: acid and base burn skin and eyes. Practice with water only.

#include <ModbusMaster.h>
#include "ph_logic.h"

#define USB_PRACTICE 0

#if USB_PRACTICE && !ARDUINO_USB_CDC_ON_BOOT
#error "For USB practice set: Tools > USB CDC On Boot > Enabled"
#endif

const int TX_PIN = 17, RX_PIN = 18, DIRECTION_PIN = 16;
const int ACID_PIN = 41, BASE_PIN = 42, BUTTON_PIN = 6;

// Many relay modules turn on with LOW. Then change these two lines.
const int RELAY_ON = HIGH;
const int RELAY_OFF = LOW;

ModbusMaster sensor;
PhController controller;

float ph = 0;
bool sensorOk = false;
uint8_t badReads = 0;
unsigned long lastRead = 0;
DosePump lastPump = PUMP_NONE;
bool lastLocked = false;
bool lastButton = false;

void beforeSend() { digitalWrite(DIRECTION_PIN, HIGH); }
void afterSend()  { digitalWrite(DIRECTION_PIN, LOW); }

void readSensor() {
  if (sensor.readHoldingRegisters(0, 1) == sensor.ku8MBSuccess) {
    ph = sensor.getResponseBuffer(0) / 100.0;        // 650 = 6.50
    badReads = 0;
    // pH of a nutrient tank is never near 0 or 14. Such a value is a fault.
    sensorOk = ph > 2.0 && ph < 12.0;
  } else {
    if (badReads < 255) badReads++;
    if (badReads >= 3) sensorOk = false;             // one lost message is normal
  }
}

void setPumps(DosePump pump) {
  digitalWrite(ACID_PIN, pump == PUMP_ACID ? RELAY_ON : RELAY_OFF);
  digitalWrite(BASE_PIN, pump == PUMP_BASE ? RELAY_ON : RELAY_OFF);
}

void setup() {
  // Safe start: output first, then OFF at once. The ESP32 ignores digitalWrite before pinMode.
  pinMode(ACID_PIN, OUTPUT);
  pinMode(BASE_PIN, OUTPUT);
  setPumps(PUMP_NONE);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  Serial.begin(115200);

#if USB_PRACTICE
  Serial0.begin(9600);
  sensor.begin(1, Serial0);
#else
  pinMode(DIRECTION_PIN, OUTPUT);
  afterSend();
  Serial1.begin(9600, SERIAL_8N1, RX_PIN, TX_PIN);
  sensor.begin(1, Serial1);
  sensor.preTransmission(beforeSend);
  sensor.postTransmission(afterSend);
#endif

  controller.settings.mixMs = 15000;     // 15 seconds for the lab. Real tank: longer.
}

void loop() {
  // Only a new press counts. A stuck button must not unlock again and again.
  bool button = digitalRead(BUTTON_PIN) == LOW;
  if (button && !lastButton) controller.unlock();
  lastButton = button;

  // Reading Modbus can wait up to 2 seconds. So never read while a pump is on.
  if (lastPump == PUMP_NONE && millis() - lastRead >= 1000) {
    lastRead = millis();
    readSensor();
    Serial.printf("pH %.2f  sensor %s  doses this hour %u\n",
                  ph, sensorOk ? "ok" : "FAULT", controller.dosesThisHour);
  }

  DosePump pump = controller.update(millis(), ph, sensorOk);
  if (pump != lastPump) {
    setPumps(pump);
    Serial.println(pump == PUMP_ACID ? ">>> ACID pump on"
                 : pump == PUMP_BASE ? ">>> BASE pump on" : ">>> pumps off");
    lastPump = pump;
  }
  if (controller.locked != lastLocked) {
    lastLocked = controller.locked;
    if (lastLocked) Serial.println("LOCKED: too many doses. Check the bottles and the sensor.");
  }
}
