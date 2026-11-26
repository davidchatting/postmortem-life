# Creature firmware

An illusion of life from movement, sound and light. The main board breathes with
its servo and LED strip; presence from the PIR nodes or a bump to the accelerometer
wakes it.

```
pio run -e main -t upload    # the creature
pio run -e node -t upload    # each of the two PIR sensor nodes
pio device monitor           # logs, including accelerometer bump sizes
```

| Build | Board | What it does |
|---|---|---|
| `main` | main | The creature: breathes, wakes on PIR presence or a bump |
| `node` | PIR nodes | Broadcasts motion over ESP-NOW (ignores the PIR for 60 s after power-up); onboard LED blinks during warm-up, then shows the PIR output |
| `receiver` | any ESP32 | Test: onboard LED lights for 3 s after motion from either node; prints the sender's MAC |
| `breathe` | main | Servo and LED breathing only: no WiFi, ESP-NOW, accelerometer or sound |
| `pickup` | main | Off until the accelerometer feels it move, then sound trigger and LEDs on for 1 s |
| `servotest` | main | Diagnostic: holds the servo pin high, then low, then sweeps it, reporting each on serial |

## Pins on the main board PCB

Servo D13, LEDs D2 (through the TIP120), sound trigger GPIO17 (used by `pickup`).
`main` still has the sound triggers on D26/D25/D33 and the accelerometer on D21/D22,
from the old schematic; check them against the PCB. The KiCad main board project and
`docs/circuit.svg` predate the PCB pin changes and are out of date.

GPIO2 is a boot strapping pin: nothing may pull it high at reset, or the board won't
enter download mode for flashing.

## Open issues

- The servo is driven with ESP32Servo (544-2400 us, as in a test sketch that worked on
  D13). The builds that use it, `main` and `breathe`, haven't been tested on the PCB
  since the switch. `breathe` only swings the servo 3 degrees either side of centre,
  which may be too small to see.
- `pickup` didn't find the ADXL345 on its first run. It now prints an I2C scan at
  boot and tries both addresses (0x53 and 0x1D).

## Before first power-up

1. Set the boost module to 12 V before connecting the LED strip.
2. Disconnect the servo from its mechanism, then set `SERVO_CENTRE`, `SERVO_MIN` and
   `SERVO_MAX` in `src/main/main.cpp` so it can't reach a hard stop.
3. Copy three sound files to the sound board over its USB port:

| File | Used for | Sound board trigger |
|---|---|---|
| `T00.WAV` | Waking | `#0` |
| `T01.WAV` | Occasional murmur while awake | `#1` |
| `T02.WAV` | Sigh when going dormant | `#2` |

## Tuning

Everything is at the top of `src/main/main.cpp`.

- `ACCEL_WAKE_G`: raise it if the creature's own breathing wakes it.
- `LED_MAX_DUTY`: leave at 0.5 until the boost module is tested for heat and sag.
- `AWAKE_HOLD_MS`: how long it stays awake after the last presence.
- `BREATH_DORMANT_S`, `BREATH_AWAKE_S`: breath length.

PIR nodes ignore motion for the first 60 seconds after power-up while the sensor settles.
