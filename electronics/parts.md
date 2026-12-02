# Parts

Quantities cover the main board and both sensor nodes. Main board references match the
final PCB design in [`kicad/main/`](kicad/main/); node references match
[`kicad/node/`](kicad/node/).

## PCB

| Part | Qty | Ref | Link |
|---|---|---|---|
| Main board PCB, 70 × 55 mm, two layers | 1 | Main | Gerbers and drill files in [`kicad/main/jlcpcb/`](kicad/main/jlcpcb/) (zipped as [`jlcpcb.zip`](kicad/main/jlcpcb.zip)), made by JLCPCB |
| M3 mounting hole with 10 mm spacer | 2 | H1, H2 (main) | |

## Modules

| Part | Qty | Ref | Link |
|---|---|---|---|
| ELEGOO ESP-WROOM-32 dev board, 30-pin, micro-USB | 3 | A1 (main), U1 (node) | [Ubuy](https://www.ubuy.co.nl/en/productuk/MVNSF5SS0-2pcs-esp-wroom-32-development) |
| Adafruit Audio FX Mini Sound Board | 1 | U1 (main) | [Pimoroni](https://shop.pimoroni.com/products/adafruit-audio-fx-mini-sound-board-wav-ogg-trigger?variant=1107534017), [Adafruit 2342 (2 MB)](https://www.adafruit.com/product/2342), [Adafruit 2341 (16 MB)](https://www.adafruit.com/product/2341) |
| GY-291 ADXL345 accelerometer | 1 | U2 (main, reverse of PCB) | [RobotShop UK](https://uk.robotshop.com/products/cytron-adxl345-3-axis-accelerometer-breakout-gy-291) |
| Adjustable boost module, 22 µH, MT3608 type, set to 12 V | 1 | U3 (main) | [Amazon UK](https://www.amazon.co.uk/gp/product/B0C5HXZ6HT/) |
| USB-C PD trigger board (JZK), DIP switch set to 5 V | 1 | U4 (main, reverse of PCB) | No product link yet |
| Hailege PAM8302 2.5 W mono class D amplifier | 1 | U5 (main, reverse of PCB) | No product link yet. [Adafruit's guide to this design](https://learn.adafruit.com/adafruit-pam8302-mono-2-5w-class-d-audio-amplifier.md?view=all) |
| MG996R metal gear servo, 180° | 1 | J1 (main) | [The Pi Hut](https://thepihut.com/products/towerpro-servo-motor-mg996r-metal-gear-180) |
| Flexible silicone neon-like LED strip, 12 V, 1 m | 1 | J2 (main) | [The Pi Hut](https://thepihut.com/products/flexible-silicone-neon-like-led-strip-1-meter-1), [Adafruit 3860 (red)](https://www.adafruit.com/product/3860) |
| PIR motion sensor, HW-416A | 2 | J1 (node) | [The Pi Hut](https://thepihut.com/products/pir-motion-sensor-module) |

## Components

| Part | Qty | Ref | Link |
|---|---|---|---|
| FQP30N06L logic-level N-channel MOSFET, TO-220 | 1 | Q2 (main) | [onsemi datasheet](https://www.onsemi.com/download/data-sheet/pdf/fqp30n06l-d.pdf) |
| Axial resistor, 0.25 W (gate resistor; value not recorded in the schematic) | 1 | R1 (main) | |
| Electrolytic capacitor, radial, 5 mm, 2.5 mm lead spacing, across 5 V (value not recorded) | 1 | C1 (main) | |
| Electrolytic capacitor, radial, 5 mm, 2.5 mm lead spacing, across 12 V, rated 25 V or more (value not recorded) | 1 | C2 (main) | |

## Connectors

| Part | Qty | Ref | Link |
|---|---|---|---|
| 2-way screw terminal, 3.5 mm, Phoenix PT 1,5/2-3,5-H, for the LED strip | 1 | J2 (main) | |
| 1x15 female header, 2.54 mm | 6 | A1 (main), U1 (nodes) | [Bits & Parts](https://www.bitsandparts.nl/en/header-pin-socket-female-1x15-pins-p1901840) |
| 1x11 female header, 2.54 mm | 2 | U1 (main) | [Pololu 1021](https://www.pololu.com/product/1021) |
| 1x8 female header, 2.54 mm | 1 | U2 (main) | [Pololu 1018](https://www.pololu.com/product/1018) |
| 1x5 female header, 2.54 mm | 1 | U5 (main) | [Pololu 1015](https://www.pololu.com/product/1015) |
| 1x3 female header, 2.54 mm | 2 | J1 (node) | [Pololu 1013](https://www.pololu.com/product/1013) |
| Male pin header, 1x3, 2.54 mm, for the servo | 1 | J1 (main) | [Pimoroni](https://shop.pimoroni.com/products/break-away-headers) |

## Power and speaker

| Part | Qty | Ref | Link |
|---|---|---|---|
| USB-C power supply, 5 V at 3 A or more | 1 | Into U4 (main) | Not recorded yet |
| Micro-USB power adapter, 5 V | 2 | Sensor nodes | [The Pi Hut power supplies](https://thepihut.com/collections/raspberry-pi-power-supplies) |
| Small 8 Ω speaker, in the main housing behind the speaker grill | 1 | Wired to the U5 outputs | Reusing one of an existing stereo pair |

## Notes on these links

- The ESP32 link is a similar ELEGOO listing. The original Amazon listing should replace it.
- Buy the 180° MG996R, not the 360° continuous-rotation version, which can't hold a position.
- The GY-291 listing is one seller's version of a common module, so check the pin order
  matches `GND`, `VCC`, `CS`, `INT1`, `INT2`, `SDO`, `SDA`, `SCL`.
- The PIR listing doesn't name the HW-416A. Check its pin order under the dome.
- These listings were found on 2026-11-09, and stock and URLs may change.
