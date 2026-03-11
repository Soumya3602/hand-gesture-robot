#include <Wire.h>
#include <WiFi.h>

int16_t AcX, AcY, AcZ;
float roll, pitch;

void setup() {
  Wire.begin(21, 22); 
  Serial.begin(115200);

  // Wake up MPU6050
  Wire.beginTransmission(0x68);
  Wire.write(0x6B);
  Wire.write(0);
  Wire.endTransmission(true);
  Serial.println("MPU6050 Initialized Successfully");
}

void readMPU() {
  Wire.beginTransmission(0x68);
  Wire.write(0x3B);
  Wire.endTransmission(false);
  Wire.requestFrom(0x68, 6, true);

  if (Wire.available() == 6) {
    AcX = Wire.read() << 8 | Wire.read();
    AcY = Wire.read() << 8 | Wire.read();
    AcZ = Wire.read() << 8 | Wire.read();

    pitch = atan2(AcY, AcZ) * 57.3;
    roll = atan2(AcX, AcZ) * 57.3;
  } else {
    Serial.println("MPU6050 NOT CONNECTED!");
  }
}

void loop() {
  readMPU();

  Serial.print("Roll: ");
  Serial.print(roll);
  Serial.print(" | Pitch: ");
  Serial.print(pitch);
  Serial.print(" | X: ");
  Serial.print(AcX);
  Serial.print(" | Y: ");
  Serial.print(AcY);
  Serial.print(" | Z: ");
  Serial.println(AcZ);

  String data = String(roll) + "," + String(pitch);
  delay(200);
}