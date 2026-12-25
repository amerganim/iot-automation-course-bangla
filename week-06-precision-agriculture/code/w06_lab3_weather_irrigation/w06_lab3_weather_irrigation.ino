// Lab 6.3 - Ask the weather before you water
//
// If much rain is coming, the pump can wait. This saves water and money.
// Weather data: open-meteo.com. No key is needed for learning.
// For a business you must read their rules and buy a plan.
//
// Library: "ArduinoJson". Needs ESP32 core 3.3.13 or newer.

#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include "secrets.h"

// The place of your field. Find it in Google Maps (right click).
const float LATITUDE = 23.99;            // example: Gazipur
const float LONGITUDE = 90.42;

const float ENOUGH_RAIN = 5.0;           // mm. More than this: do not water.
const int ENOUGH_CHANCE = 60;            // percent

struct Weather {
  bool ok = false;
  float rainMm = 0;                      // rain today and tomorrow
  int chance = 0;                        // highest chance of rain (%)
  float cropWaterMm = 0;                 // water that the field loses in one day
};

Weather readWeather() {
  Weather result;
  WiFiClientSecure client;
  client.useBuiltinCACertBundle();
  HTTPClient http;

  String url = "https://api.open-meteo.com/v1/forecast?latitude=" + String(LATITUDE, 2) +
               "&longitude=" + String(LONGITUDE, 2) +
               "&daily=precipitation_sum,precipitation_probability_max,et0_fao_evapotranspiration"
               "&timezone=Asia%2FDhaka&forecast_days=2";
  http.useHTTP10(true);                  // simple answer, easy for ArduinoJson
  http.begin(client, url);
  int code = http.GET();

  if (code == 200) {
    JsonDocument doc;
    DeserializationError error = deserializeJson(doc, http.getStream());
    if (!error) {
      JsonObject daily = doc["daily"];
      result.rainMm = daily["precipitation_sum"][0].as<float>() +
                      daily["precipitation_sum"][1].as<float>();
      result.chance = max(daily["precipitation_probability_max"][0].as<int>(),
                          daily["precipitation_probability_max"][1].as<int>());
      result.cropWaterMm = daily["et0_fao_evapotranspiration"][0].as<float>();
      result.ok = true;
    }
  } else {
    Serial.printf("Weather server error: %d\n", code);
  }
  http.end();
  return result;
}

bool canWater(const Weather &weather) {
  if (!weather.ok) return true;          // no weather data: use only the soil sensor
  bool rainIsComing = weather.rainMm >= ENOUGH_RAIN && weather.chance >= ENOUGH_CHANCE;
  return !rainIsComing;
}

void setup() {
  Serial.begin(115200);
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_NAME, WIFI_PASSWORD);
  Serial.print("Connecting");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  configTime(6 * 3600, 0, "pool.ntp.org", "time.google.com");
  while (time(nullptr) < 1700000000) delay(500);
  Serial.println(" OK");
}

void loop() {
  Weather weather = readWeather();
  if (weather.ok) {
    Serial.printf("Rain in 2 days: %.1f mm (chance %d %%)\n", weather.rainMm, weather.chance);
    Serial.printf("The field loses about %.1f mm of water today.\n", weather.cropWaterMm);
  }
  Serial.println(canWater(weather) ? "Decision: watering is allowed."
                                   : "Decision: wait. Rain is coming.");
  delay(30UL * 60UL * 1000UL);           // 30 minutes. Do not ask too often.
}
