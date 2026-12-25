// Lab 0.2 - C++ practice. No wiring is needed.
//
// You will practice: variables, if, for, arrays, functions and HEX numbers.
// Open the Serial Monitor. Set the speed to 115200.

// A function takes values in and gives one value back.
float average(const float values[], int count) {
  float sum = 0;
  for (int i = 0; i < count; i++) {
    sum = sum + values[i];
  }
  return sum / count;
}

void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println("--- 1) Variables: boxes that keep a value ---");
  int machineCount = 3;          // whole number
  float temperature = 36.5;      // number with a decimal point
  bool fanOn = false;            // true or false
  String place = "Gazipur";      // text
  Serial.print("Machines: ");
  Serial.println(machineCount);
  Serial.print("Place: ");
  Serial.println(place);

  Serial.println("--- 2) if: make a decision ---");
  if (temperature > 35.0) {
    fanOn = true;
    Serial.println("Too hot. Fan ON.");
  } else {
    Serial.println("Temperature is OK.");
  }
  Serial.print("fanOn = ");
  Serial.println(fanOn);         // 1 means true, 0 means false

  Serial.println("--- 3) for: do it again and again ---");
  for (int i = 1; i <= machineCount; i++) {
    Serial.print("Checking machine ");
    Serial.println(i);
  }

  Serial.println("--- 4) array and function ---");
  float readings[5] = {30.0, 31.0, 32.0, 33.0, 34.0};
  Serial.print("Average temperature: ");
  Serial.println(average(readings, 5));

  Serial.println("--- 5) one number, three ways to write it ---");
  int number = 26;
  Serial.print("Decimal: ");
  Serial.println(number);        // 26
  Serial.print("Binary:  ");
  Serial.println(number, BIN);   // 11010
  Serial.print("Hex:     ");
  Serial.println(number, HEX);   // 1A
}

void loop() {
  // Empty. All the work is done one time in setup().
}
