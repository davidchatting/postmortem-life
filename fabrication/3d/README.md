# 3D models

Printable parts, designed in Fusion 360, as binary STL in millimetres. The folders match
the `main` and `node` builds in [`software/firmware/`](../../software/firmware/) and
[`electronics/kicad/`](../../electronics/kicad/).

## `main/`: main board housing and breathing mechanism

| File | Size (mm) | What it is |
|---|---|---|
| [`main-housing.stl`](main/main-housing.stl) | 76 × 63 × 49 | Holds the main board electronics and the speaker |
| [`main-lid.stl`](main/main-lid.stl) | 80 × 74 × 23 | Lid for the housing |
| [`speaker-grill.stl`](main/speaker-grill.stl) | 70 × 31 × 4 | Protects the speaker; four M3 holes |
| [`rib-pusher.stl`](main/rib-pusher.stl) | 110 × 60 × 60 | Bulb on the servo that pushes the rib cage from the inside, so the wearable breathes |

## `node/`: PIR sensor node enclosure (print two)

| File | Size (mm) | What it is |
|---|---|---|
| [`node-front.stl`](node/node-front.stl) | 60 × 60 × 32 | Front with a 23 mm hole for the PIR dome, and corner posts |
| [`node-back.stl`](node/node-back.stl) | 60 × 60 × 2 | Back plate |

## Adding parts

Name files `<assembly>-<part>.stl` or `<part>.stl` inside the assembly's folder, in
lowercase with hyphens. Keep versions in git rather than in file names.

Where possible, add the part as STEP (Fusion 360: File > Export > STEP) rather than STL.
On every push the [STEP to STL](../../.github/workflows/step2stl.yml) workflow converts
each `.step` under `fabrication/3d/` to an `.stl` of the same name next to it, using
[`fabrication/step2stl.py`](../step2stl.py), and commits it. Don't edit those STLs
by hand, because the next run overwrites them. STLs without a STEP file are left alone.
After pushing a STEP, `git pull` to get the generated STL.

Fusion 360 sources (`.f3d`) can go next to their STEP with the same name.
