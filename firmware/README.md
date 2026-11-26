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
| `breathe` | main | Servo and LED breathing only: no WiFi, ESP-NOW, accelerometer or sound |

## Pins on the main board PCB

Servo D13, LEDs D2 (through the TIP120), sound trigger GPIO17 (one trigger only).
The accelerometer is assumed to be on SDA D21 / SCL D22, from the old schematic, and
hasn't been confirmed on the PCB. The KiCad main board project and `docs/circuit.svg`
predate the PCB pin changes and are out of date.

GPIO2 is a boot strapping pin: nothing may pull it high at reset, or the board won't
enter download mode for flashing.

## Open issues

- The servo is driven with ESP32Servo (544-2400 us, as in a test sketch that worked on
  D13). The builds that use it, `main` and `breathe`, haven't been tested on the PCB
  since the switch. `breathe` only swings the servo 3 degrees either side of centre,
  which may be too small to see.
- The ADXL345 wasn't found on the PCB in an earlier test. `main` now prints an I2C
  scan at boot and tries both addresses (0x53 and 0x1D).

## Before first power-up

1. Set the boost module to 12 V before connecting the LED strip.
2. Disconnect the servo from its mechanism, then set `SERVO_CENTRE`, `SERVO_MIN` and
   `SERVO_MAX` in `src/main/main.cpp` so it can't reach a hard stop.
3. Copy the wake sound to the sound board over its USB port as `T00.WAV`, on the
   trigger wired to GPIO17. It plays once each time the creature wakes.

## Tuning

Everything is at the top of `src/main/main.cpp`.

- `ACCEL_WAKE_G`: raise it if the creature's own breathing wakes it.
- `LED_MAX_DUTY`: leave at 0.5 until the boost module is tested for heat and sag.
- `AWAKE_HOLD_MS`: how long it stays awake after the last presence.
- `BREATH_DORMANT_S`, `BREATH_AWAKE_S`: breath length.

PIR nodes ignore motion for the first 60 seconds after power-up while the sensor settles.
