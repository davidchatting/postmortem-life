# Electronics

- [`circuit.svg`](circuit.svg): wired circuit diagram of the main board and a sensor
  node, drawn from the final PCB design and matching the firmware.
- [`parts.md`](parts.md): parts list with suppliers.
- [`kicad/main/`](kicad/main/): final main board design (KiCad 9 project `postmortem-life-main`):
  schematic, 70 × 55 mm PCB, and the Gerber and drill files sent to JLCPCB
  ([`jlcpcb.zip`](kicad/main/jlcpcb.zip)).
  The ADXL345, PAM8302 and USB-C PD trigger sit on the reverse of the board.
- [`kicad/node/`](kicad/node/): PIR sensor node schematic, built twice.
- [`kicad/lib/`](kicad/lib/): custom KiCad symbols and footprints for the modules, used
  by the main board project.

## Circuit

Drawn from the final main board design in [`kicad/main/`](kicad/main/); it matches the
firmware.

![Circuit diagram of the main board and sensor node, with every connection drawn as a wire](circuit.svg)
