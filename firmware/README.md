# Creature firmware

An illusion of life from movement, sound and light. The main board breathes with
its servo and LED strip; presence from the PIR nodes or a bump to the accelerometer
wakes it.

```
pio run -e main -t upload    # the creature
pio run -e node -t upload    # each of the two PIR sensor nodes
pio device monitor           # logs, including accelerometer bump sizes
```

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
