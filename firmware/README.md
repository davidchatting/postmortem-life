# Techno-flesh form firmware

An illusion of life from movement, sound and light. The main board keeps an activity
level from 0 (rest) to 1 (active). Presence at a PIR node raises it a little, being
picked up raises it more, and it fades over time. Activity sets the time between
breaths. Each breath is a short sequence that starts with the sound. After
`SERVO_START_DELAY_S` the servo swings away from `SERVO_CENTRE` over `SERVO_MOVE_TIME_S`
(further when more active), then detaches and holds there until the next breath returns
it to centre. Below a minimum activity the servo stays detached. After
`LIGHT_START_DELAY_S` the LEDs pulse, brighter when more active.

```
pio run -e main -t upload    # the techno-flesh form
pio run -e node -t upload    # each of the two PIR sensor nodes
pio device monitor           # logs: activity, breath period, bump sizes
```

| Build | Board | What it does |
|---|---|---|
| `main` | main | The techno-flesh form: breathes faster with presence and pickup |
| `node` | PIR nodes | Broadcasts motion over ESP-NOW (ignores the PIR for 60 s after power-up); onboard LED blinks during warm-up, then shows the PIR output |

## Pins on the main board PCB

Servo D13, LEDs D2 (through the TIP120), sound trigger GPIO17 (one trigger only).
The accelerometer is assumed to be on SDA D21 / SCL D22, from the old schematic, and
hasn't been confirmed on the PCB. The KiCad main board project and `docs/circuit.svg`
predate the PCB pin changes and are out of date.

GPIO2 is a boot strapping pin: nothing may pull it high at reset, or the board won't
enter download mode for flashing.

## Open issues

- The servo is driven with ESP32Servo (544-2400 us, as in a test sketch that worked on
  D13). `main` hasn't been tested on the PCB since the switch.
- The servo moving may itself register as a pickup on the accelerometer. If activity
  keeps topping itself up, raise `PICKUP_G`.
- The ADXL345 wasn't found on the PCB in an earlier test. `main` now prints an I2C
  scan at boot and tries both addresses (0x53 and 0x1D).

## Before first power-up

1. Set the boost module to 12 V before connecting the LED strip.
2. Disconnect the servo from its mechanism, then set `SERVO_CENTRE`, `SERVO_MIN` and
   `SERVO_MAX` in `src/main/main.cpp` so it can't reach a hard stop. Every servo
   position is clamped to `SERVO_MIN`-`SERVO_MAX`.
3. Copy the breath sound (three seconds, [`sound/T00HOLDL.WAV`](../sound/)) to the sound
   board over its USB port as `T00HOLDL.WAV`, on the trigger wired to GPIO17. The `HOLDL` (hold to play) name
   matters: on breaths shorter than the sample the trigger is released just before
   the next breath, which only cuts the sound short in hold mode. A plain `T00.WAV`
   always plays to the end.

## Tuning

Everything is in the Tuning section at the top of `src/main/main.cpp`.

- `ACT_PRESENCE`, `ACT_PICKUP`, `ACT_HALF_LIFE_S`: how much each input adds, and how
  fast activity fades.
- `ACT_PRESENCE_MAX`, `ACT_PICKUP_MIN`: presence alone stops at the first; a pickup
  always reaches at least the second, and also makes it breathe at once, so being
  picked up always looks different from someone walking past.
- `BREATH_REST_S`, `BREATH_ACTIVE_S`: time between breaths at rest and fully active.
- `LIGHT_REST`, `LIGHT_ACTIVE`, `LIGHT_FADE_IN_S`, `LIGHT_FADE_OUT_S`, `LIGHT_DELAY_S`:
  the light pulse.
- `SERVO_START_DELAY_S`, `LIGHT_START_DELAY_S`: when the servo and the light start after
  the sound, on each breath.
- `SERVO_MOVE_TIME_S`: how long the servo takes to swing.
- `SERVO_ACT_MIN`: the servo detaches below this activity.
- `SERVO_REST_SWING`, `SERVO_ACTIVE_SWING`: degrees the servo swings from `SERVO_CENTRE`
  on each breath.
- `SOUND_ACT_MIN`, `SOUND_MS`, `SOUND_GAP_MS`: which breaths get the sound, the
  sample length, and how long before the next breath the trigger is released.
- `PICKUP_G`: bump size that counts as a pickup.
- `LED_MAX_DUTY`: leave at 0.5 until the boost module is tested for heat and sag.

Each input and output is one line in `loop()`; comment a line out to switch it off.

PIR nodes ignore motion for the first 60 seconds after power-up while the sensor settles.
