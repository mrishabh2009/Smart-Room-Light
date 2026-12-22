# Smart Room Light — Test Results

## Test setup

The project was tested in Wokwi with an ESP32 DevKit V1, LDR module, PIR motion sensor, room LED, security LED, and piezo buzzer.

Configured threshold: `DARK_THRESHOLD = 2000`.

In this simulation configuration:
- Reading ≤ 2000: treated as bright.
- Reading > 2000: treated as dark.
- PIR LOW (0): no motion.
- PIR HIGH (1): motion detected.

## Functional test matrix

| Test | LDR reading | Light condition | PIR output | Room LED | Security LED | Buzzer |
|---|---:|---|---:|---|---|---|
| 1 | 1024 | Bright | 0 | OFF | OFF | OFF |
| 2 | 1024 | Bright | 1 | OFF | ON | Tone active |
| 3 | 2111 | Dark | 0 | OFF | OFF | OFF |
| 4 | 2111 | Dark | 1 | ON | ON | Tone active |

**Outcome:** All four tested combinations produced the expected outputs.

## Observations

1. In bright conditions without motion, all outputs remain OFF.
2. In bright conditions with motion, the room LED remains OFF while the security LED and buzzer activate.
3. In dark conditions without motion, the room LED remains OFF because motion is required to switch it on.
4. In dark conditions with motion, both LEDs and the buzzer activate.
5. The Serial Monitor reports the LDR reading, PIR state, and room-light state.
6. Wokwi displayed its blue music-note indicator when the buzzer tone command was active.

## Limitations

- Results are from simulation and do not replace physical hardware testing.
- The LDR threshold is a fixed value and must be calibrated for the actual sensor and room.
- The buzzer is a single-frequency 1000 Hz alert rather than a custom melody.
- The system does not store motion events or retain data after a restart.
- PIR modules can need a warm-up period and may keep their output HIGH briefly after detecting motion.

## Future improvements

- Calibrate the threshold and consider hysteresis to avoid flickering near the boundary.
- Add a configurable alert tone or mute option.
- Add a display for live sensor values and status.
- Add wireless notifications or event logging.
- Test the design on physical hardware and document measured readings.
