"""Check Linux map headers, visibility, geography, continents, plots and their live ownership offline."""

import argparse
import hashlib
import json
from pathlib import Path
import runpy
import struct
import subprocess


def compare(check, reader, data, label):
    start = reader.pos
    state = reader.map()
    assert reader.pos == reader.end
    blocks = {r["name"]: data[r["start"]:r["end"]] for r in reader.ranges}
    header = state["header"]
    plots = state["plots"]
    metadata = bytearray()

    def words(values):
        metadata.extend(struct.pack(f"<{len(values)}I", *values))

    def rows(values):
        values = list(values)
        words([len(values), *values])

    # Use dense, synthetic definition indices for observed hashes. Resource
    # arrays serialize in collection order, which the map header supplies.
    def hashes(values):
        rows(sorted(set(values) - {0xFFFFFFFF}))

    rows([header["size_hash"]])
    hashes([c["type_hash"] for c in state["continents"]] + [p["continent_hash"] for p in plots])
    hashes(p["city"]["wonder"] for p in plots if p["city"])
    hashes(p["terrain_hash"] for p in plots)
    hashes(p["feature_hash"] for p in plots)
    rows(h for h, _ in header["resources"])
    area = state["areas"]["entries"][0][1]
    rows(h for h, _ in area["improvements"])
    rows(h for h, _ in area["yields"][0])
    visibility = dict(state["visibility"])
    rows(visibility)
    supplied = ("units", "components")
    words([len(blocks[name]) for name in supplied])
    rebuilt = ("header", "visibility", "areas", "landmasses", "regions", "continents", "features", "plots")
    expected = bytearray().join(blocks[name] for name in rebuilt)
    # Match the live post-load lookups independently from the serialized
    # explicit sight and recipient lists. Each grant contributes once.
    combined = {player: [0] * len(plots) for player in visibility}
    for player, view in visibility.items():
        own = next(layer["values"] for layer in view["layers"] if layer["id"] == 0x11351026)
        grants, blockers = map(dict, view["shared"])
        for recipient in grants:
            if recipient == player or recipient not in blockers:
                combined[recipient] = [a + b for a, b in zip(combined[recipient], own)]
    for player, view in visibility.items():
        expected += struct.pack("<i", player)
        for revealed, count in zip(view["revealed"], combined[player]):
            expected += struct.pack("<Bh", revealed, count)
    for plot in plots:
        city = plot["city"]
        fields = (city["owner"], city["owning"], city["working"]) if city else (-1, 0xFFFFFFFF, 0xFFFFFFFF)
        expected += struct.pack("<bII", *fields)
    result = subprocess.run([check, "--archive"], input=metadata + data[start:reader.end] + b"!",
                            stdout=subprocess.PIPE, check=True)
    if result.stdout != expected:
        offset = next((i for i, (a, b) in enumerate(zip(result.stdout, expected)) if a != b),
                      min(len(result.stdout), len(expected)))
        raise ValueError(f"{label} differs at byte {offset}")
    print(f"{label} matched {len(visibility)} visibility instances ({len(blocks['visibility'])} bytes), "
          f"{len(state['areas']['entries'])} areas, "
          f"{len(state['landmasses']['entries'])} landmasses, "
          f"{len(state['regions']['regions']['entries'])} regions, "
          f"{len(state['regions']['chokepoints']['entries'])} chokepoints, "
          f"{len(state['features']['entries'])} layouts, {len(plots)} plots, {sum(bool(p['city']) for p in plots)} city attributes, "
          f"{len(blocks['plots'])} plot bytes")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("research", type=Path)
    parser.add_argument("--check", type=Path, default=Path("target/cpp/check_map_stream"))
    args = parser.parse_args()
    root = args.research
    reader = runpy.run_path(str(root / "tools/linux/map_state_audit.py"))["Reader"]
    trace = json.loads((root / "evidence/linux/map-state.json").read_text())["streams"][0]
    placement = (root / "artifacts/linux-placement-metadata/native-1/save.bin").read_bytes()
    if hashlib.sha256(placement).hexdigest() != "ff31f4c543e073e13080f456eb9698467c06a13509570558fb3ba5b31e89d884":
        raise ValueError("unexpected placement save")
    compare(args.check, reader(placement, trace["start"], trace["end"]), placement, "placement")
    folder = root / "artifacts/linux-small-city-plot-purchase/native-small-city-plot-purchase-2/action"
    for name, digest in [
        ("before", "e686c42dcaa7f9140ddcbe50375af3715f94e270aaa894bb0620580a394cd61c"),
        ("after", "66e150bafd45d765f447ae9ce412d7d7dc32cc07e8f3816599b9966e0b245770"),
        ("city-plot-purchase-completed", "172ca74bdae245e8143fd455a3f9747b043f02e27a040eaa9a75082822dbe0cc"),
    ]:
        data = (folder / f"{name}-map--1-0.bin").read_bytes()
        if hashlib.sha256(data).hexdigest() != digest:
            raise ValueError(f"unexpected {name} map")
        compare(args.check, reader(data), data, name)


if __name__ == "__main__":
    main()
