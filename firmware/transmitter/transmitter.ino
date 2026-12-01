#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>
#include <Wire.h>
#include <MPU6050.h>

RF24 radio(9, 10);
MPU6050 mpu;

const byte address[6] = "00001";
char command = 'S';
unsigned long lastSerialTime;

void setup() {
  Serial.begin(9600);

  radio.begin();
  radio.openWritingPipe(address);
  radio.setPALevel(RF24_PA_LOW);
  radio.stopListening();

  Wire.begin();
  mpu.initialize();

  Serial.println("Ready");
}

void loop() {
  if (Serial.available()) {
    command = Serial.read();
    lastSerialTime = millis();
  }
  else if (millis() - lastSerialTime > 1500) {
    int16_t ax, ay, az;
    mpu.getAcceleration(&ax, &ay, &az);
    command =
      (abs(ax) < 3000 && abs(ay) < 3000) ? 'S' :
      (ax < -8000) ? 'F' :
      (ax > 8000) ? 'B' :
      (ay > 8000) ? 'R' :
      (ay < -8000) ? 'L' : command;
  }
  radio.write(&command, sizeof(command));
  delay(50);
}
