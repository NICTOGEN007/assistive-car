# Known safety issues

These are in the firmware as written. The car should be tested on blocks, with a way to cut power.

1. **No receiver failsafe.** If the transmitter loses power or goes out of range while the car is moving, the car keeps moving.
2. **A command can carry over from computer control to gesture control.** After serial input stops, a tilt between the two thresholds keeps the last command.
3. **Unknown serial characters stop the car.** A newline sent after a command replaces it with a character the receiver treats as stop.

[`failsafe.patch`](failsafe.patch) addresses all three. It has **not been tested on the hardware** or compiled with the Arduino toolchain, so it is not applied. To try it, from the repository root:

```sh
git apply docs/failsafe.patch
```
