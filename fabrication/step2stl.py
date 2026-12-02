#!/usr/bin/env python3
"""Convert STEP files to binary STL, writing each next to its source.

    python fabrication/step2stl.py fabrication/3d/main/rib-pusher.step ...
    python fabrication/step2stl.py         # every .step / .stp under fabrication/3d/
"""
import sys
from pathlib import Path

import cadquery as cq

TOLERANCE_MM = 0.05  # largest distance from the mesh to the true surface
ANGULAR_RAD = 0.1    # largest angle between neighbouring facets on curves


def convert(step: Path) -> Path:
    stl = step.with_suffix(".stl")
    shape = cq.importers.importStep(str(step))
    cq.exporters.export(shape, str(stl), tolerance=TOLERANCE_MM,
                        angularTolerance=ANGULAR_RAD)
    bb = shape.val().BoundingBox()
    print(f"{step} -> {stl}  ({bb.xlen:.1f} x {bb.ylen:.1f} x {bb.zlen:.1f} mm)")
    return stl


if __name__ == "__main__":
    root = Path(__file__).resolve().parent
    paths = [Path(p) for p in sys.argv[1:]] or sorted(
        p for p in (root / "3d").rglob("*") if p.suffix.lower() in (".step", ".stp"))
    for p in paths:
        convert(p)
