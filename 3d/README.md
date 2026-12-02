# 3D models

Printable parts, exported from Fusion 360 as binary STL in millimetres. The folders match
the `main` and `node` builds in [`firmware/`](../firmware/) and [`kicad/`](../kicad/).

## `main/`: inside the techno-flesh form

| File | Size (mm) | What it is |
|---|---|---|
| [`main-housing.stl`](main/main-housing.stl) | 76 × 63 × 49 | Holds the main board electronics and the speaker |
| [`main-lid.stl`](main/main-lid.stl) | 80 × 74 × 23 | Lid for the housing |
| [`speaker-grill.stl`](main/speaker-grill.stl) | 70 × 31 × 4 | Protects the speaker; four M3 holes |
| [`rib-pusher.stl`](main/rib-pusher.stl) | 110 × 60 × 60 | Bulb on the servo that pushes the rib cage from the inside, so the form breathes |

## `node/`: PIR sensor node enclosure (print two)

| File | Size (mm) | What it is |
|---|---|---|
| [`node-front.stl`](node/node-front.stl) | 60 × 60 × 32 | Front with a 23 mm hole for the PIR dome, and corner posts |
| [`node-back.stl`](node/node-back.stl) | 60 × 60 × 2 | Back plate |

## Adding parts

Name files `<assembly>-<part>.stl` or `<part>.stl` inside the assembly's folder, in
lowercase with hyphens. Keep versions in git rather than in file names. Put Fusion 360
sources (`.f3d`) next to their STL with the same name.
