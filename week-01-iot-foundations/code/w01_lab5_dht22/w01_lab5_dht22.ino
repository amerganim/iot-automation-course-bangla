// Lab 1.5 (B) - Temperature and humidity with DHT22
//
// Use this lab if you have a DHT22. It is easy to buy in Bangladesh.
// It also works in the free Wokwi simulator.
//
// Library: "DHT sensor library" by Adafruit
// Wiring : DHT22 VCC -> 3V3, GND -> GND, DATA -> GPIO 6

#include <DHT.h>

const int DHT_PIN = 6;
DHT dht(DHT_PIN, DHT22);

void setup() {
  Serial.begin(115200);
  dht.begin();
}

void loop() {
  delay(2000);                       // DHT22 is slow. Read every 2 seconds.

  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();

  if (isnan(temperature) || isnan(humidity)) {
    Serial.println("Reading failed. Check the wires.");
    return;
  }

  Serial.print("Temperature: ");
  Serial.print(temperature, 1);
  Serial.print(" C   Humidity: ");
  Serial.print(humidity, 1);
  Serial.println(" %");
}
