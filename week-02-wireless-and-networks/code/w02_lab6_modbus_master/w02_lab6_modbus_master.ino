// Lab 2.6 - Read an industrial sensor with Modbus RTU
//
// Library: "ModbusMaster" by Doc Walker
//
// WAY A - Real sensor with RS-485 (USB_PRACTICE = 0)
//   MAX485 module:  DI -> GPIO 17    RO -> GPIO 18    DE and RE -> GPIO 16
//                   VCC -> 3V3 (use a 3.3 V module)   GND -> GND
//                   A -> sensor A    B -> sensor B
//
// WAY B - No sensor. Your PC becomes the sensor (USB_PRACTICE = 1)
//   Use a board with two USB ports. Connect BOTH ports to the PC.
//   Tools > USB CDC On Boot > Enabled
//   Run tools/modbus_slave_sim.py on the "COM" (UART) port.
//   Open the Serial Monitor on the "USB" port.

#include <ModbusMaster.h>

#define USB_PRACTICE 0

#if USB_PRACTICE && !ARDUINO_USB_CDC_ON_BOOT
#error "For USB practice set: Tools > USB CDC On Boot > Enabled"
#endif

const uint8_t SLAVE_ID = 1;              // the address of the sensor
const long BAUD = 9600;                  // read it in the sensor manual
const int TX_PIN = 17, RX_PIN = 18, DIRECTION_PIN = 16;

ModbusMaster sensor;

void beforeSend() { digitalWrite(DIRECTION_PIN, HIGH); }  // talk
void afterSend()  { digitalWrite(DIRECTION_PIN, LOW); }   // listen

const char *errorWord(uint8_t code) {
  switch (code) {
    case 0x01: return "sensor does not know this function";
    case 0x02: return "wrong register address";
    case 0x03: return "wrong value or wrong register count";
    case 0xE0: return "answer came from a different slave ID";
    case 0xE2: return "no answer. Check A/B wires, slave ID, baud rate, power";
    case 0xE3: return "broken message (CRC). Check cable and noise";
    default:   return "other error";
  }
}

void setup() {
  Serial.begin(115200);
#if USB_PRACTICE
  Serial0.begin(BAUD);
  sensor.begin(SLAVE_ID, Serial0);
#else
  pinMode(DIRECTION_PIN, OUTPUT);
  afterSend();
  Serial1.begin(BAUD, SERIAL_8N1, RX_PIN, TX_PIN);
  sensor.begin(SLAVE_ID, Serial1);
  sensor.preTransmission(beforeSend);
  sensor.postTransmission(afterSend);
#endif
  Serial.println("Modbus master started.");
}

void loop() {
  // Read 2 holding registers. Start from address 0.
  uint8_t result = sensor.readHoldingRegisters(0, 2);

  if (result == sensor.ku8MBSuccess) {
    uint16_t raw0 = sensor.getResponseBuffer(0);
    uint16_t raw1 = sensor.getResponseBuffer(1);

    // The manual tells you the scale. Here: 650 means 6.50 and 254 means 25.4
    Serial.printf("pH: %.2f   Temperature: %.1f C   (raw: %u, %u)\n",
                  raw0 / 100.0, raw1 / 10.0, raw0, raw1);
  } else {
    Serial.printf("Error 0x%02X: %s\n", result, errorWord(result));
  }

  delay(1000);
}
