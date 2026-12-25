// Lab 1.5 (A) - Temperature and humidity with SHT31 (I2C)
//
// Library: "Adafruit SHT31 Library" (install it in Library Manager)
// Wiring : SHT31 VIN -> 3V3, GND -> GND, SDA -> GPIO 8, SCL -> GPIO 9

#include <Wire.h>
#include <Adafruit_SHT31.h>

const int SDA_PIN = 8;
const int SCL_PIN = 9;

Adafruit_SHT31 sht31;
bool sensorFound = false;

// Ask every I2C address: "Is anybody there?"
void scanI2C() {
  Serial.println("Searching for I2C devices...");
  int found = 0;
  for (uint8_t address = 1; address < 127; address++) {
    Wire.beginTransmission(address);
    if (Wire.endTransmission() == 0) {
      Serial.print("  Found a device at 0x");
      Serial.println(address, HEX);
      found++;
    }
  }
  if (found == 0) {
    Serial.println("  Nothing found. Check SDA, SCL, 3V3 and GND wires.");
  }
}

void setup() {
  Serial.begin(115200);
  delay(500);
  Wire.begin(SDA_PIN, SCL_PIN);
  scanI2C();
  sensorFound = sht31.begin(0x44);   // some modules use 0x45
}

void loop() {
  if (!sensorFound) {
    Serial.println("SHT31 not found. Trying again...");
    sensorFound = sht31.begin(0x44);
    delay(2000);
    return;
  }

  float temperature = sht31.readTemperature();
  float humidity = sht31.readHumidity();

  if (isnan(temperature) || isnan(humidity)) {
    Serial.println("Reading failed.");
    sensorFound = false;
  } else {
    Serial.print("Temperature: ");
    Serial.print(temperature, 1);
    Serial.print(" C   Humidity: ");
    Serial.print(humidity, 1);
    Serial.println(" %");
  }

  delay(2000);
}
