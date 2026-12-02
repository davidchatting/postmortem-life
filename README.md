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
              accelerometer (ADXL345) ──►     └── 12 V LED strip (via MOSFET and boost): the glow
              USB-C PD trigger (5 V) ──►
```

## Repository

| Folder | Contents |
|---|---|
| [`software/`](software/) | [`firmware/`](software/firmware/): PlatformIO project with the `main` build for the wearable and the `node` build for the two PIR sensor nodes; its README covers flashing, tuning and the first power-up. [`sound/`](software/sound/): the breath sample for the sound board. |
| [`electronics/`](electronics/) | [`circuit.svg`](electronics/circuit.svg): wired circuit diagram of the main board and a sensor node. [`parts.md`](electronics/parts.md): parts list with suppliers. [`kicad/`](electronics/kicad/): the final main board schematic, PCB and JLCPCB fabrication files, and the PIR sensor node schematic (KiCad 9). |
| [`fabrication/`](fabrication/) | [`3d/`](fabrication/3d/): 3D models of the main housing, speaker grill and rib pusher, and the PIR node enclosures, with STLs made from STEP files. [`photos/`](fabrication/photos/): photos of the build. |

The circuit diagram below is drawn from the final main board design in
[`electronics/kicad/main/`](electronics/kicad/main/) and matches the firmware.

## Circuit

![Circuit diagram of the main board and sensor node, with every connection drawn as a wire](electronics/circuit.svg)

## Credits

- **Artists:** Stacey Pitsillides and Ellen Sampson
- **Wearable design and fabrication:** Anna Popovich
- **Sound design:** Andy Olley
- **Creative technologists:** David Chatting and Clive Wright
