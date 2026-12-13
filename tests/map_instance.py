"""Compare map flood fills to the archived Linux save without running the engine."""

import argparse
from binascii import crc32
import hashlib
import io
import json
from pathlib import Path
import runpy
import subprocess


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("research", type=Path)
    parser.add_argument("--check", type=Path, default=Path("target/cpp/check_map_instance"))
    args = parser.parse_args()
    root = args.research
    reader = runpy.run_path(str(root / "tools/linux/map_state_audit.py"))["Reader"]
    trace = json.loads((root / "evidence/linux/map-state.json").read_text())["streams"][0]
    data = (root / "artifacts/linux-placement-metadata/native-1/save.bin").read_bytes()
    if hashlib.sha256(data).hexdigest() != "ff31f4c543e073e13080f456eb9698467c06a13509570558fb3ba5b31e89d884":
        raise ValueError("unexpected original save")
    state = reader(data, trace["start"], trace["end"]).map()
    names = [base + suffix for base in ("GRASS", "PLAINS", "DESERT", "TUNDRA", "SNOW")
             for suffix in ("", "_HILLS", "_MOUNTAIN")] + ["COAST", "OCEAN"]
    terrain = {crc32(("TERRAIN_" + name).encode()) ^ 0xffffffff: i for i, name in enumerate(names)}
    # Hypothesis only. Earlier geography could have preceded these wonder
    # edits. Keep Vesuvius impassable, consistent with a volcanic peak.
    peaks = {crc32(("FEATURE_" + name).encode()) ^ 0xffffffff
             for name in ("IKKIL", "TORRES_DEL_PAINE", "DEVILSTOWER")}
    crater = crc32(b"FEATURE_CRATER_LAKE") ^ 0xffffffff
    for inferred in (False, True):
        rows = io.StringIO()
        for p in state["plots"]:
            kind, blocked = terrain[p["terrain_hash"]], (p["flags"] >> 13) & 1
            if inferred and p["feature_hash"] in peaks:
                blocked = 0
            if inferred and p["feature_hash"] == crater:
                kind = 0
            print(kind, blocked, p["area_id"], p["landmass_id"], file=rows)
        for _, a in state["areas"]["entries"]:
            print(*a["scalars"][:2], *a["bounds"], *a["flags"], file=rows)
        for _, land in state["landmasses"]["entries"]:
            print(land["id"], land["count"], land["water"], *land["centroid_delta"], file=rows)
        mode = "--inferred" if inferred else "--archive"
        subprocess.run([args.check, mode], input=rows.getvalue(), text=True, check=True)


if __name__ == "__main__":
    main()
