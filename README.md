# postmortem-life

An illusion of life from movement, sound and light. A servo expands the rib cage in a
shallow sine wave and an LED strip breathes with it. Presence, from two PIR sensor nodes
or a bump to the accelerometer, wakes the creature.

- `firmware/`: PlatformIO project with the `main` and `node` builds. See its README.
- `kicad/main/`: main board schematic (KiCad 9).
- `kicad/node/`: PIR sensor node schematic, built twice. Powered by USB adapter and linked
  to the main board over ESP-NOW.

The schematics have footprints assigned, ready for PCB layout.
