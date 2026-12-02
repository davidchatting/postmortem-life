# postmortem-life

The breathing wearable made for
[Postmortem Life](https://www.northumbria.ac.uk/about-us/our-schools/school-of-design-arts-and-creative-industries/gallery-north/postmortem-life/),
an exhibition by artists Stacey Pitsillides and Ellen Sampson at Gallery North,
Northumbria University, Newcastle upon Tyne (26 November – 16 December 2026).

This repository documents the wearable: its software, electronics and fabrication.

## The wearable

An illusion of life from movement, sound and light. The wearable breathes: a servo pushes
its rib cage out from the inside, a sound board plays a breath and an LED strip glows
within it. The more active it is, the faster and brighter it breathes. People nearby
(seen by two PIR sensor nodes) and being picked up (felt by an accelerometer) raise its
activity, which fades back to rest over a few minutes.

```
 PIR node ──┐  ESP-NOW                       ┌── servo (MG996R) + rib pusher: the rib cage rises
 PIR node ──┴──────────►  main board (ESP32) ─┼── sound board + amplifier + speaker: the breath
              accelerometer (ADXL345) ──►     └── 12 V LED strip (via TIP120 and boost): the glow
              USB-C 5 V input ──►
```

## Repository

| Folder | Contents |
|---|---|
| [`software/`](software/) | [`firmware/`](software/firmware/): PlatformIO project with the `main` build for the wearable and the `node` build for the two PIR sensor nodes; its README covers flashing, tuning and the first power-up. [`sound/`](software/sound/): the breath sample for the sound board. |
| [`electronics/`](electronics/) | [`circuit.svg`](electronics/circuit.svg): wired circuit diagram of the main board and a sensor node. [`parts.md`](electronics/parts.md): parts list with suppliers. [`kicad/`](electronics/kicad/): main board schematic and PCB, and the PIR sensor node schematic (KiCad 9). |
| [`fabrication/`](fabrication/) | [`3d/`](fabrication/3d/): 3D models of the main housing, speaker grill and rib pusher, and the PIR node enclosures, with STLs made from STEP files. [`photos/`](fabrication/photos/): photos of the build. |

The circuit diagram below matches the built PCB and the firmware. The KiCad main board
project is out of date: the built PCB moved the servo to D13, the LEDs to D2 and the
sound trigger to GPIO17, and takes 5 V from a USB-C module.

## Circuit

![Circuit diagram of the main board and sensor node, with every connection drawn as a wire](electronics/circuit.svg)

## Credits

- **Artists:** Stacey Pitsillides and Ellen Sampson
- **Wearable design and fabrication:** Anna Popovich
- **Sound design:** Andy Olley
- **Creative technologists:** David Chatting and Clive Wright
