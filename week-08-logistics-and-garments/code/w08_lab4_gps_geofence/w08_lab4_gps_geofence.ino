// Lab 8.4 - GPS tracker with geofence
//
// The tracker tells us when a truck comes to the warehouse or leaves it.
//
// Library: "TinyGPSPlus" by Mikal Hart
// Wiring : NEO-6M VCC -> 3V3 (or 5V, see your module), GND -> GND
//          GPS TX -> GPIO 18, GPS RX -> GPIO 17
// Go outside or near a window. The first fix can take some minutes.

#include <TinyGPSPlus.h>
#include "geofence.h"

const int GPS_RX_PIN = 18;               // connect to GPS TX
const int GPS_TX_PIN = 17;               // connect to GPS RX

TinyGPSPlus gps;
Geofence warehouse(23.8759, 90.3795, 150);   // example place, 150 m circle
unsigned long lastReport = 0;

void setup() {
  Serial.begin(115200);
  Serial1.begin(9600, SERIAL_8N1, GPS_RX_PIN, GPS_TX_PIN);
}

void loop() {
  while (Serial1.available()) {
    gps.encode(Serial1.read());
  }

  if (millis() - lastReport < 2000) return;
  lastReport = millis();

  if (gps.charsProcessed() < 10) {
    Serial.println("No data from the GPS module. Check TX and RX.");
    return;
  }
  if (!gps.location.isValid() || gps.location.age() > 5000) {
    Serial.printf("Searching for satellites... (%d found)\n", (int)gps.satellites.value());
    return;
  }

  double lat = gps.location.lat();
  double lon = gps.location.lng();
  int event = warehouse.update(lat, lon);

  Serial.printf("%.6f, %.6f  speed %.0f km/h  distance %.0f m  %s\n",
                lat, lon, gps.speed.kmph(),
                distanceMeters(warehouse.latitude, warehouse.longitude, lat, lon),
                warehouse.inside ? "INSIDE" : "outside");
  if (event == 1)  Serial.println(">>> The truck arrived.");
  if (event == -1) Serial.println(">>> The truck left.");
}
