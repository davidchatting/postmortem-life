# postmortem-life

The breathing "techno-flesh" form made for **Postmortem Life**, an exhibition by artists
Stacey Pitsillides and Ellen Sampson at Gallery North, Northumbria University, Newcastle
upon Tyne (26 November – 16 December 2026).

This repository documents the techno-flesh form: how it works, its circuits, 3D models and
firmware.

## The exhibition

Postmortem Life imagines an alternative immortality that seeps across biological and
data bodies, a feminist immortality in which we overwrite ourselves and merge into one
another until no origin remains to reanimate. The gallery holds draped fabric, a
sinkhole with a dark pool that catches the artists' film *Caught Between Slides of
Screen*, and a cushioned plinth where visitors lounge beside the breathing form. Visitors
are invited to sit, hold it and breathe with it.

- [Exhibition page](https://www.northumbria.ac.uk/about-us/our-schools/school-of-design-arts-and-creative-industries/gallery-north/postmortem-life/)

## The techno-flesh form

An illusion of life from movement, sound and light. The form breathes: a servo
moves its body, a sound board plays a breath and an LED strip glows from inside. The
more active it is, the faster and brighter it breathes. People nearby (seen by two PIR
sensor nodes) and being picked up (felt by an accelerometer) raise its activity, which
fades back to rest over a few minutes.

```
 PIR node ──┐  ESP-NOW                       ┌── servo (MG996R): the body moves
 PIR node ──┴──────────►  main board (ESP32) ─┼── sound board + amplifier + speaker: the breath
              accelerometer (ADXL345) ──►     └── 12 V LED strip (via TIP120): the glow
```

## Repository

| Folder | Contents |
|---|---|
| [`firmware/`](firmware/) | PlatformIO project: the `main` build for the form and the `node` build for the two PIR sensor nodes. Its README covers flashing, tuning and the first power-up. |
| [`kicad/main/`](kicad/main/) | Main board schematic and PCB (KiCad 9). |
| [`kicad/node/`](kicad/node/) | PIR sensor node schematic, built twice. Each node runs from a USB adapter. |
| [`sound/`](sound/) | The breath sample for the sound board, and how to install it. |
| [`docs/parts.md`](docs/parts.md) | Parts list with suppliers. |
| [`docs/circuit.svg`](docs/circuit.svg) | Wired circuit diagram of the main board and a sensor node. |
| [`3d/`](3d/) | 3D models: the main housing, speaker grill and rib pusher, and the PIR node enclosures. |
| [`docs/photos/`](docs/photos/) | Photos of the form and installation (to be added). |

The KiCad main board project and `docs/circuit.svg` are out of date. The built PCB moved
the servo to D13, the LEDs to D2 and the sound trigger to GPIO17; the firmware has the
current pins.

## Circuit

![Circuit diagram of the main board and sensor node, with every connection drawn as a wire](docs/circuit.svg)

## Credits

- **Artists:** Stacey Pitsillides and Ellen Sampson
- **Wearable design and fabrication:** Anna Popovich
- **Sound design:** Andy Olley
- **Creative technologists:** David Chatting and Clive Wright
- **Photography:** Jennine Wilson
- **Installation:** Linda Lightley, Callum Lovell, Gary Pogue, Lesley-Anne Pace and Ross Frew

Supported by Research and Innovation at Northumbria University and the School of Design,
Arts and Creative Industries.
