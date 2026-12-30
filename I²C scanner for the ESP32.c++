#include <Wire.h>

const int SDA_PIN = 21;
const int SCL_PIN = 22;

void setup() {
  Serial.begin(115200);
  delay(1000);                       // let the serial port settle

  Wire.begin(SDA_PIN, SCL_PIN);      // start I²C as master
  Serial.println("\nI2C Scanner");
  Serial.printf("SDA = GPIO%d, SCL = GPIO%d\n", SDA_PIN, SCL_PIN);
}

void loop() {
  byte error, address;
  int deviceCount = 0;

  Serial.println("Scanning...");

  for for (address = 0x08; address <= 0x77; address++) {
    // Transmit to the address, expect an ACK
    Wire.beginTransmission(address);
    error = Wire.endTransmission();

    if (error == 0) {
      Serial.printf("I2C device found at address 0x%02X\n", address);
      deviceCount++;
    }
    // error == 2: received NACK on data
    // error == 4: other error
  }

  if (deviceCount == 0) {
    Serial.println("No I2C devices found");
  } else {
    Serial.printf("%d device(s) found\n", deviceCount);
  }

  Serial.println("Scan complete. Restarting in 5 s\n");
  delay(5000);
}