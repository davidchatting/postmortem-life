# KiCad parts library

Custom symbols (`.kicad_sym`) and footprints (`.pretty`) for the modules on the boards.
The main board project loads them through its project library tables
([`../main/sym-lib-table`](../main/sym-lib-table) and
[`../main/fp-lib-table`](../main/fp-lib-table)), so nothing needs installing.

| Library | Symbol | Footprint | Part |
|---|---|---|---|
| `Adafruit_AudioFX_Mini` | yes | socket | Adafruit Audio FX Mini sound board (pin order from Adafruit's EZ-SFX Mini.brd) |
| `ESP32_DevKit_30P` | yes | socket | ELEGOO ESP32 30-pin dev board (not used by the final main board) |
| `FQP30N06L` | yes | standard TO-220 | Logic-level N-channel MOSFET |
| `GY-291_ADXL345` | yes | socket | GY-291 ADXL345 accelerometer breakout |
| `MT3608_Boost` | yes | module | MT3608-type adjustable boost module |
| `PAM8302` | yes | socket | PAM8302 2.5 W mono amplifier (Hailege) |
| `USB-C_PD_Trigger` | yes | DIP | USB-C PD trigger board (JZK) |

The ESP32 footprint, servo header, screw terminal and mounting holes on the main board
come from the SL libraries in KiCad's Plugin and Content Manager (`PCM_SL_*`), and the
rest from KiCad's standard libraries.

Some outlines and pad positions were estimated from listings and photos (noted in each
part's description); they were checked against the real modules when the PCB was made.
