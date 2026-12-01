# Wireless Multi-Modal Assistive RC Car

An Arduino robotic car that can be driven by **hand gestures, eye movements, a keyboard or an Android app**. It was built as a college team project to explore control methods for people who may find conventional controllers hard to use. It is a prototype, not a certified assistive device.

![The car](docs/images/car.jpg)

## How it works

```text
Hand tilt (MPU6050) ----------------+
                                    +--> Arduino Uno (transmitter)
Eye tracking / keyboard (serial) ---+              |
                                          nRF24L01, 2.4 GHz
                                                   |
                                        Arduino Uno (receiver)
                                                   |
                                        TB6612FNG --> motors
```

The Android app is a separate directional controller.

| Command | Action |
|---|---|
| `F` | Forward |
| `B` | Backward |
| `L` | Left |
| `R` | Right |
| `S` | Stop |

**Gesture control** uses the MPU6050's accelerometer. A tilt of roughly 30° selects a direction and holding the hand nearly level (within about 10°) stops. In between, the previous command is held.

Computer commands take priority; gesture control resumes 1.5 seconds after serial input stops.

![Gesture glove](docs/images/gesture-glove.jpg)

## Repository

| Path | Contents |
|---|---|
| `firmware/transmitter/` | Gesture reading, serial input and radio transmit |
| `firmware/receiver/` | Radio receive and motor control |
| `software/` | Computer and Android code (not yet added) |
| `docs/wiring.md` | Pin connections and power notes |
| `docs/safety.md` | Known issues and an untested fix |

## Hardware

2 × Arduino Uno, 2 × nRF24L01, MPU6050, TB6612FNG, 4 × DC gear motors, 4-wheel chassis, Li-ion battery pack (12.6 V max), 100 µF capacitor. The computer controls also need a webcam. Total cost was about ₹4,780.

## Upload the firmware

1. In the Arduino IDE, install the **RF24** and **MPU6050** libraries.
2. Wire the boards as in [docs/wiring.md](docs/wiring.md).
3. Upload `firmware/receiver` to the car and `firmware/transmitter` to the controller.
4. Read [docs/safety.md](docs/safety.md) before powering the motors.

## Demo

Video coming soon.

## Limitations and next steps

- Eye tracking depends on lighting and needs calibration for different users.
- Gesture control can react to unintended hand movements.
- Next: failsafe testing, battery monitoring, obstacle detection.

## Contributors

| Members | Contributions |
|---|---|
| Fahad, Saad | Hardware development and software implementation |
| Mehfuza, Keerthana | Android application, project report and presentation |

This was a college team project, built in about one week.

## License

Released under the [MIT License](LICENSE).
