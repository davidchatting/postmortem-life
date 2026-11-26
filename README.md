# postmortem-life

An illusion of life from movement, sound and light. The creature breathes with a servo,
an LED strip and a sound, faster and brighter the more active it is. People nearby (two
PIR sensor nodes) and being picked up (an accelerometer) raise its activity, which fades
over time.

- `firmware/`: PlatformIO project with the `main` and `node` builds. See its README.
- `kicad/main/`: main board schematic (KiCad 9).
- `kicad/node/`: PIR sensor node schematic, built twice. Powered by USB adapter and linked
  to the main board over ESP-NOW.

The schematics have footprints assigned, ready for PCB layout.

## Circuit

![Circuit diagram of the main board and sensor node, with every connection drawn as a wire](docs/circuit.svg)

## Parts

Quantities cover the main board and both sensor nodes. Reference designators match the
schematics.

### Modules

| Part | Qty | Ref | Link |
|---|---|---|---|
| ELEGOO ESP-WROOM-32 dev board, 30-pin, micro-USB | 3 | U1 | [Ubuy](https://www.ubuy.co.nl/en/productuk/MVNSF5SS0-2pcs-esp-wroom-32-development) |
| GY-291 ADXL345 accelerometer | 1 | U2 (main) | [RobotShop UK](https://uk.robotshop.com/products/cytron-adxl345-3-axis-accelerometer-breakout-gy-291) |
| Adafruit Audio FX Mini Sound Board | 1 | U3 (main) | [Pimoroni](https://shop.pimoroni.com/products/adafruit-audio-fx-mini-sound-board-wav-ogg-trigger?variant=1107534017), [Adafruit 2342 (2 MB)](https://www.adafruit.com/product/2342), [Adafruit 2341 (16 MB)](https://www.adafruit.com/product/2341) |
| Hailege PAM8302 2.5 W mono class D amplifier | 1 | U4 (main) | No product link yet. [Adafruit's guide to this design](https://learn.adafruit.com/adafruit-pam8302-mono-2-5w-class-d-audio-amplifier.md?view=all) |
| MG996R metal gear servo, 180° | 1 | J2 (main) | [The Pi Hut](https://thepihut.com/products/towerpro-servo-motor-mg996r-metal-gear-180) |
| Adjustable boost module, 22 µH, MT3608 type | 1 | U5 (main) | [Amazon UK](https://www.amazon.co.uk/gp/product/B0C5HXZ6HT/) |
| Flexible silicone neon-like LED strip, 12 V, 1 m | 1 | J6 (main) | [The Pi Hut](https://thepihut.com/products/flexible-silicone-neon-like-led-strip-1-meter-1), [Adafruit 3860 (red)](https://www.adafruit.com/product/3860) |
| PIR motion sensor, HW-416A | 2 | J1 (node) | [The Pi Hut](https://thepihut.com/products/pir-motion-sensor-module) |

### Components

| Part | Qty | Ref | Link |
|---|---|---|---|
| TIP120 NPN Darlington, TO-220 | 1 | Q1 (main) | [onsemi datasheet](https://www.onsemi.com/pdf/datasheet/tip120-d.pdf), [DigiKey](https://www.digikey.ca/en/products/detail/onsemi/TIP120/1052441) |
| 1 kΩ 0.25 W axial resistor | 1 | R1 (main) | [Rapid (pack of 100)](https://www.rapidonline.com/truohm-cr-025-1k-carbon-film-resistor-0-25w-pack-of-100-62-0370) |
| 1000 µF 10 V radial capacitor, 10 mm, 5 mm lead spacing | 1 | C1 (main) | [DigiKey UK, Panasonic ECA-1AHG102](https://www.digikey.co.uk/en/products/detail/panasonic-industry/ECA-1AHG102/245120) |
| 1000 µF 25 V low-ESR radial capacitor, 12.5 mm, 5 mm lead spacing | 1 | C2 (main) | [DigiKey, Panasonic EEU-FC1E102B](https://www.digikey.com/en/products/detail/panasonic-industry/EEU-FC1E102B/2689617) |

### Connectors

| Part | Qty | Ref | Link |
|---|---|---|---|
| 2-way screw terminal, 5.08 mm, Phoenix MKDS 1,5/2-5,08 | 2 | J1, J6 (main) | [RS UK](https://uk.rs-online.com/p/pcb-terminal-blocks/1930564) |
| 1x15 female header, 2.54 mm | 6 | U1 (main and nodes) | [Bits & Parts](https://www.bitsandparts.nl/en/header-pin-socket-female-1x15-pins-p1901840) |
| 1x11 female header, 2.54 mm | 2 | U3 (main) | [Pololu 1021](https://www.pololu.com/product/1021) |
| 1x8 female header, 2.54 mm | 1 | U2 (main) | [Pololu 1018](https://www.pololu.com/product/1018) |
| 1x5 female header, 2.54 mm | 1 | U4 (main) | [Pololu 1015](https://www.pololu.com/product/1015) |
| 1x3 female header, 2.54 mm | 2 | J1 (node) | [Pololu 1013](https://www.pololu.com/product/1013) |
| Male pin header strip, 2.54 mm, break to 1x3 and 1x2 | 1 | J2, JP1 (main) | [Pimoroni](https://shop.pimoroni.com/products/break-away-headers) |
| 2.54 mm shorting jumper | 1 | JP1 (main) | [The Pi Hut (25-pack)](https://thepihut.com/products/2-54mm-shorting-jumpers-25-pack) |

### Power and speaker

| Part | Qty | Ref | Link |
|---|---|---|---|
| USB power bank, 5 V at 3 A or more from one port | 1 | J1 (main) | Not chosen yet |
| Micro-USB power adapter, 5 V | 2 | Sensor nodes | [The Pi Hut power supplies](https://thepihut.com/collections/raspberry-pi-power-supplies) |
| Small 8 Ω speaker | 1 | Wired to the U4 terminal | Reusing one of an existing stereo pair |

### Notes on these links

- The ESP32 link is a similar ELEGOO listing. The original Amazon listing should replace it.
- Buy the 180° MG996R, not the 360° continuous-rotation version, which can't hold a position.
- The GY-291 listing is one seller's version of a common module, so check the pin order
  matches `GND`, `VCC`, `CS`, `INT1`, `INT2`, `SDO`, `SDA`, `SCL`.
- The PIR listing doesn't name the HW-416A. Check its pin order under the dome.
- The boost module, amplifier and accelerometer footprints use estimated dimensions. Print the PCB 1:1
  and check the real modules against it before ordering.
- The TIP120 is listed as obsolete at DigiKey, though it is still widely sold.
- These listings were found on 2026-11-09, and stock and URLs may change.
