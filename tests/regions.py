"""Check map analysis and region ownership from the private Linux Map archive."""

import argparse
import hashlib
import io
import json
from pathlib import Path
import runpy
import subprocess


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("research", type=Path)
    parser.add_argument("--check", type=Path, default=Path("target/cpp/check_regions"))
    args = parser.parse_args()
    root = args.research
    reader = runpy.run_path(str(root / "tools/linux/map_state_audit.py"))["Reader"]
    trace = json.loads((root / "evidence/linux/map-state.json").read_text())["streams"][0]
    data = (root / "artifacts/linux-placement-metadata/native-1/save.bin").read_bytes()
    if hashlib.sha256(data).hexdigest() != "ff31f4c543e073e13080f456eb9698467c06a13509570558fb3ba5b31e89d884":
        raise ValueError("unexpected original save")
    state = reader(data, trace["start"], trace["end"]).map()
    areas = {a["scalars"][0]: a["flags"] for _, a in state["areas"]["entries"]}
    rows = io.StringIO()
    for p in state["plots"]:
        # Infer passability at analysis time independently of the saved region IDs.
        water, mountain, _ = areas[p["area_id"]]
        print(p["area_id"], p["landmass_id"], water, mountain, p["region_id"], file=rows)
    for _, p in state["regions"]["chokepoints"]["entries"]:
        start, end = p["endpoints"]
        print(p["id"], *start, *end, len(p["points"]), file=rows)
        for x, y in p["points"]:
            print(x, y, file=rows)
        print(len(p["joined_areas"]), *p["joined_areas"], file=rows)
    for _, region in state["regions"]["regions"]["entries"]:
        print(region["id"], region["count"], region["area"], region["chokepoint"],
              len(region["joined"]), *region["joined"], file=rows)
    subprocess.run([args.check, "--archive"], input=rows.getvalue(), text=True, check=True)


if __name__ == "__main__":
    main()
