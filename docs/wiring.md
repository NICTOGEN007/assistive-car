# Wiring

Pin numbers are taken from the sketches. Power connections are the usual ones for these modules; check them against your build.

## nRF24L01 (same on both Arduino Unos)

| nRF24L01 | Arduino Uno |
|---|---|
| CE | D9 |
| CSN | D10 |
| SCK | D13 |
| MOSI | D11 |
| MISO | D12 |
| VCC | **3.3 V (not 5 V)** |
| GND | GND |

A 100 µF capacitor across VCC and GND helps keep the module's supply stable.

## Transmitter: MPU6050

| MPU6050 module | Arduino Uno |
|---|---|
| SDA | A4 |
| SCL | A5 |
| VCC | 5 V |
| GND | GND |

## Receiver: TB6612FNG motor driver

| TB6612FNG | Connect to |
|---|---|
| PWMA | D5 |
| AIN1 | D2 |
| AIN2 | D3 |
| PWMB | D6 |
| BIN1 | D7 |
| BIN2 | D8 |
| STBY | D4 |
| VCC | 5 V |
| VM | Motor battery |
| GND | Common ground with Arduino and battery |

The four motors are split into left and right pairs, one pair per driver channel. If the car turns the wrong way, swap the channel outputs or motor leads.

## Power

The battery pack is a Li-ion pack, 12.6 V maximum. The TB6612FNG's motor supply limit is close to this (13.5 V operating), and many hobby gear motors are rated well below it. The sketch runs the motors at about half duty cycle (127 of 255); check your motor rating before raising it.
