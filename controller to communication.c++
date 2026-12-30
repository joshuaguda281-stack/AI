#include <Wire.h>

void setup() {
  Serial.begin(115200);

  Wire.begin(21, 22); // SDA, SCL
}

void loop() {
  Wire.beginTransmission(0x48);
  byte error = Wire.endTransmission();

  if (error == 0) {
    Serial.println("Device found!");
  }

  else {
    Serial.println("Device not found!");
  }

  delay(2000);
}