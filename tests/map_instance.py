"""Check map geography and optional script edits against the archived Linux save."""

import argparse
from binascii import crc32
import hashlib
import io
import json
from pathlib import Path
import runpy
import subprocess
from xml.etree import ElementTree


def compare_choices(check, state, assets):
    base = assets / "Base/assets/gameplay/data"
    expansion = assets / "DLC/expansion2/data"

    def read(path, checksum, table):
        xml = path.read_bytes()
        if hashlib.sha256(xml).hexdigest() != checksum:
            raise ValueError(f"unexpected definition file {path}")
        return ElementTree.fromstring(xml).findall(f"{table}/Row")

    terrain = read(base / "terrains.xml",
                   "7cdb891a271bd3292cb5accd5b96c3054aa086c51a20db766f39d996644e7fc8", "Terrains")
    features = read(base / "features.xml",
                    "7383f7936fedafef87cfcf3513cf54e5117f9fafdbdfedff1cd40b13e1b03211", "Features")
    features += read(expansion / "expansion1_features.xml",
                     "b4eda4824f917b8f740be5e60e9b1a844f262405b54a1c9bdfd0fa1596990207", "Features")
    features += read(expansion / "expansion2_features.xml",
                     "d0ac5524d1b8b67cdd29edd2efa0ee09b4460c8610591c74d825c3470edd2e64", "Features")

    def key(name):
        return crc32(name.encode()) ^ 0xffffffff

    def flag(value):
        return int(value in ("true", "1"))

    plots, header = state["plots"], state["header"]
    # Only the fields used for terrain, impassability and natural wonders.
    # Feature indices are local. Resource order comes from the saved header.
    used = {p["feature_hash"] for p in plots} - {0xffffffff}
    features = [r for r in features if key(r.attrib["FeatureType"]) in used]
    if len(features) != len(used):
        raise ValueError("incomplete or duplicate feature definitions")
    rows = io.StringIO()
    print(len(terrain), file=rows)
    for row in terrain:
        print(key(row.attrib["TerrainType"]), flag(row.get("Water")), flag(row.get("Impassable")), file=rows)
    print(len(features), file=rows)
    for row in features:
        print(key(row.attrib["FeatureType"]), flag(row.get("NaturalWonder")),
              flag(row.get("Impassable")), row.get("Tiles", 1), file=rows)
    print(len(header["resources"]), *(h for h, _ in header["resources"]), file=rows)
    for p in plots:
        print(p["terrain_hash"], p["feature_hash"], p["feature_layout"],
              p["resource_hash"], p["resource_count"], file=rows)
    layouts = [layout["plots"] for slot, layout in state["features"]["entries"] if slot]
    print(len(layouts), file=rows)
    for members in layouts:
        print(len(members), *members, file=rows)
    print(*((p["flags"] >> 13) & 1 for p in plots), file=rows)
    print(header["land_plots"], header["natural_wonders"], file=rows)
    land = dict(header["land_resources"])
    for resource, count in header["resources"]:
        print(count, land[resource], file=rows)
    subprocess.run([check, "--choices"], input=rows.getvalue(), text=True, check=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("research", type=Path)
    parser.add_argument("--check", type=Path, default=Path("target/cpp/check_map_instance"))
    parser.add_argument("--assets", type=Path, help="also check script edits with Linux XP2 definitions")
    args = parser.parse_args()
    root = args.research
    reader = runpy.run_path(str(root / "tools/linux/map_state_audit.py"))["Reader"]
    trace = json.loads((root / "evidence/linux/map-state.json").read_text())["streams"][0]
    data = (root / "artifacts/linux-placement-metadata/native-1/save.bin").read_bytes()
    if hashlib.sha256(data).hexdigest() != "ff31f4c543e073e13080f456eb9698467c06a13509570558fb3ba5b31e89d884":
        raise ValueError("unexpected original save")
    state = reader(data, trace["start"], trace["end"]).map()
    if args.assets:
        compare_choices(args.check, state, args.assets)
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
