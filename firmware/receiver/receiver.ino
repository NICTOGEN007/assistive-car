#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>

RF24 radio(9, 10);
const byte address[6] = "00001";

#define PWMA 5
#define AIN1 2
#define AIN2 3
#define PWMB 6
#define BIN1 7
#define BIN2 8
#define STBY 4

const int speedVal = 127;
char command;

void move(bool a1, bool a2, bool b1, bool b2) {
  digitalWrite(AIN1, a1);
  digitalWrite(AIN2, a2);
  digitalWrite(BIN1, b1);
  digitalWrite(BIN2, b2);
  analogWrite(PWMA, speedVal);
  analogWrite(PWMB, speedVal);
}

void setup() {
  for (int p : {PWMA, AIN1, AIN2, PWMB, BIN1, BIN2, STBY})
    pinMode(p, OUTPUT);
  digitalWrite(STBY, HIGH);
  radio.begin();
  radio.openReadingPipe(0, address);
  radio.setPALevel(RF24_PA_LOW);
  radio.startListening();
  move(0, 0, 0, 0);
}

void loop() {
  if (!radio.available()) return;
  radio.read(&command, sizeof(command));
  switch (command) {
    case 'F': move(1,0,1,0); break;
    case 'B': move(0,1,0,1); break;
    case 'L': move(0,1,1,0); break;
    case 'R': move(1,0,0,1); break;
    default : move(0,0,0,0);
  }
}
