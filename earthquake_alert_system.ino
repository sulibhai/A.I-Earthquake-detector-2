#include <Wire.h>
#include <MPU6050.h>

MPU6050 mpu;

int buzzer = 7;
int threshold = 15000;   // Adjust if too sensitive

void setup() {
  Wire.begin();
  mpu.initialize();
  pinMode(buzzer, OUTPUT);

  if (!mpu.testConnection()) {
    while (1);  // Stop if sensor not connected
  }
}

void loop() {
  int16_t ax, ay, az;
  mpu.getAcceleration(&ax, &ay, &az);

  if (abs(ax) > threshold || abs(ay) > threshold || abs(az) > threshold) {
    digitalWrite(buzzer, HIGH);
  } else {
    digitalWrite(buzzer, LOW);
  }

  delay(200);
}
