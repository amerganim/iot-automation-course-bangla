// Lab 4.4 - Keep passwords out of the program
//
// The Wi-Fi password is saved in the board, not in the code.
// So you can share your code safely.
//
// Open the Serial Monitor (115200, "New Line"). Type one line at a time:
//   name=My Wifi          save the Wi-Fi name
//   pass=mypassword       save the Wi-Fi password
//   show                  show the settings (the password stays hidden)
//   connect               connect now
//   clear                 delete everything (do this before you sell the board)

#include <WiFi.h>
#include <Preferences.h>

Preferences settings;

void showSettings() {
  String name = settings.getString("name", "");
  String pass = settings.getString("pass", "");
  Serial.println("Wi-Fi name: " + (name.length() ? name : String("(empty)")));
  Serial.printf("Password:   %s\n", pass.length() ? "******** (saved)" : "(empty)");
}

void connectNow() {
  String name = settings.getString("name", "");
  String pass = settings.getString("pass", "");
  if (name.length() == 0) {
    Serial.println("No Wi-Fi name. Type:  name=YOUR_WIFI");
    return;
  }
  Serial.print("Connecting to " + name);
  WiFi.begin(name.c_str(), pass.c_str());
  for (int i = 0; i < 30 && WiFi.status() != WL_CONNECTED; i++) {
    delay(500);
    Serial.print(".");
  }
  Serial.println(WiFi.status() == WL_CONNECTED ? " connected" : " failed");
}

void setup() {
  Serial.begin(115200);
  delay(500);
  WiFi.mode(WIFI_STA);
  settings.begin("course", false);       // "course" is the name of our box
  showSettings();
  if (settings.isKey("name")) connectNow();
}

void loop() {
  if (!Serial.available()) return;

  String line = Serial.readStringUntil('\n');
  line.trim();

  if (line.startsWith("name=")) {
    settings.putString("name", line.substring(5));
    Serial.println("Name saved.");
  } else if (line.startsWith("pass=")) {
    settings.putString("pass", line.substring(5));
    Serial.println("Password saved.");
  } else if (line == "show") {
    showSettings();
  } else if (line == "connect") {
    connectNow();
  } else if (line == "clear") {
    settings.clear();
    WiFi.disconnect(true, true);         // also delete the copy inside the Wi-Fi driver
    Serial.println("Everything is deleted.");
  } else if (line.length() > 0) {
    Serial.println("Commands: name=...  pass=...  show  connect  clear");
  }
}
