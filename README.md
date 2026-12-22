# Smart Room Light and Motion Detection Security System

An ESP32-based room-light automation and motion-alert project built and tested in the Wokwi simulator. It uses an LDR to estimate ambient light, a PIR sensor to detect motion, two LEDs for room/security indication, and a buzzer for an audible alert.

## Features

- Automatic room lighting when the environment is dark and motion is detected.
- Security LED and buzzer alert whenever the PIR sensor detects motion.
- Adjustable light threshold in the source code.
- Serial Monitor output for live light readings, motion state, and room-light state.
- Four-condition functional test matrix.

## Circuit

The complete Wokwi circuit is shown below.

![Smart Room Light circuit](SMART%20LIGHT/CIRCUIT.png)

## Components

- ESP32 DevKit V1
- LDR sensor module (analog output)
- PIR motion sensor
- Two LEDs with current-limiting resistors
- Piezo buzzer
- Jumper wires

## Pin connections

| Component signal | ESP32 GPIO |
|---|---:|
| LDR analog output (AO) | GPIO 34 |
| PIR output (OUT) | GPIO 27 |
| Room LED | GPIO 25 |
| Security LED | GPIO 26 |
| Buzzer positive (+) | GPIO 14 |
| Buzzer negative (−) | GND |

Connect the LDR module and PIR sensor to an appropriate ESP32 supply and common ground as shown in the Wokwi circuit.

## Operating logic

The program uses `DARK_THRESHOLD = 2000`.

- LDR reading **greater than 2000** is treated as dark in this Wokwi configuration.
- LDR reading **2000 or below** is treated as bright.
- PIR output HIGH means motion detected; LOW means no motion.

The room LED turns ON only when **darkness AND motion** are both present. The security LED and buzzer turn ON whenever motion is detected, regardless of the light level. The buzzer uses a 1000 Hz tone.

> LDR module readings depend on the simulator configuration and sensor orientation. Adjust `DARK_THRESHOLD` if your measured bright/dark readings differ.

## Test results

| Test | Light reading | Light condition | Motion | Room LED | Security LED | Buzzer |
|---|---:|---|---|---|---|---|
| 1 | 1024 | Bright | No | OFF | OFF | OFF |
| 2 | 1024 | Bright | Yes | OFF | ON | ON (tone signal) |
| 3 | 2111 | Dark | No | OFF | OFF | OFF |
| 4 | 2111 | Dark | Yes | ON | ON | ON (tone signal) |

All four conditions behaved as expected in Wokwi. The blue music-note indicator was observed when the buzzer tone was active.

### Test 1 — Bright environment, no motion

![Test 1: Bright and no motion](SMART%20LIGHT/TEST1.png)

### Test 2 — Bright environment, motion detected

![Test 2: Bright and motion detected](SMART%20LIGHT/TEST2.png)

### Test 3 — Dark environment, no motion

![Test 3: Dark and no motion](SMART%20LIGHT/TEST3.png)

### Test 4 — Dark environment, motion detected

![Test 4: Dark and motion detected](SMART%20LIGHT/TEST4.png)

Detailed results and observations are in [TEST_RESULTS.md](TEST_RESULTS.md).

## Project report

The complete project documentation, including the circuit, operating logic, source code, and four simulation test cases, is available in the formatted PDF report:

[**View / download Smart Room Light Project Report (Black & Gold PDF)**](Smart_Room_Light_Black_Gold.pdf)

## Run the simulation

1. Open the Wokwi project and select an ESP32 DevKit V1.
2. Wire the components according to the pin table above.
3. Copy the contents of `sketch.ino` into the Wokwi Arduino sketch.
4. Start the simulation and open the Serial Monitor at **115200 baud**.
5. Change the LDR light level and PIR motion state to check all four test conditions.

## Limitations

- This is a simulator-based prototype; physical hardware may behave differently.
- The threshold is a fixed value and may need calibration for a real room.
- The PIR sensor can have a warm-up period and may retain its motion output briefly after movement.
- The buzzer is a simple 1000 Hz alert tone, not a custom melody.
- The system does not retain event history or visitor counts after power-off.

## Possible improvements

- Calibrate the LDR threshold using readings from the actual installation.
- Add a configurable alert pattern or a mute/enable option.
- Add an OLED display or dashboard for sensor readings and system status.
- Add event logging or wireless notifications using ESP32 connectivity.
- Add hysteresis or filtering around the light threshold to reduce rapid switching.

## Repository files

- `sketch.ino` — complete ESP32 source code.
- `SMART LIGHT/CIRCUIT.png` — circuit screenshot.
- `SMART LIGHT/TEST1.png` to `TEST4.png` — four test screenshots.
- `TEST_RESULTS.md` — test matrix, observations, and limitations.
- `Smart_Room_Light_Black_Gold.pdf` — formatted project report.
- `README.md` — project overview and setup instructions.

## Author

Created as an embedded-systems/IoT learning project using ESP32 and Wokwi.
