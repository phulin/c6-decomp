"""Compare the consecutive Barbarian and Free Cities owners in both Linux XP2 captures."""

import argparse
import hashlib
import json
import os
from pathlib import Path
import struct
import subprocess

from player_faith_stream import checked, unpack


def compare(root, check, camp, free, name):
    digest = camp["core_sha256"]
    if digest != free["core_sha256"] or camp["end"] != free["start"]:
        raise ValueError("unexpected NPC boundaries")
    data = checked(root / "linux-game-load/canonical" / f"{digest}.bin.gz", digest)
    trace = checked(root / "linux-save-normalization/checkpoint-203-owners" /
                    f"trace-{name}-1.jsonl.gz", camp["trace_sha256"])
    names = {}
    controls = {}
    for line in trace.splitlines():
        if b'"GameCore::AI::Control::Manager"' in line:
            row = json.loads(line)
            if row["event"] == "owner" and row["save"] == 1 and row["owner"] == "GameCore::AI::Control::Manager":
                controls[unpack(data, row["start"] + 4)] = data[row["start"]:row["end"]]
        if b'"GameCore::Barbarian::Instance"' not in line:
            continue
        row = json.loads(line)
        if row["event"] == "owner" and row["save"] == 1 and row["owner"] == "GameCore::Barbarian::Instance":
            names[unpack(data, row["start"] + 8)] = None
    if len(names) != 23:
        raise ValueError("unexpected tribe name catalog")
    for record in (camp, free):
        if hashlib.sha256(data[record["start"]:record["end"]]).hexdigest() != record["wire_sha256"]:
            raise ValueError("wrong manager record")
    # Only test catalog setup uses observed hashes. The C++ reader consumes
    # both managers sequentially without sizes, offsets or child boundaries.
    catalogs = [[unpack(data, camp["start"] + 24)], names]
    offset = free["start"] + 16 + 37
    for count in (116, 109):
        if unpack(data, offset) != count:
            raise ValueError("unexpected free city mask")
        catalogs.append([unpack(data, offset + 4 + 5 * i) for i in range(count)])
        offset += 4 + 5 * count
    payload = b"".join(struct.pack(f"<{len(rows)+1}I", len(rows), *rows) for rows in catalogs)
    records = b"".join(controls[player] for player in (36, 62, 63)) + data[camp["start"]:free["end"]]
    if subprocess.check_output([check, "--archive"], input=payload + records) != records:
        raise ValueError(f"NPC manager bytes differ in {name}")
    print(f"{name} matched three control records, 197 tribes and 55 free cities ({len(records)} bytes)")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("research", type=Path, nargs="?",
                        default=Path(os.environ.get("C6_RE_DIR", Path(__file__).resolve().parents[2] / "c6-re")))
    parser.add_argument("--check", type=Path, default=Path("target/cpp/check_npc_stream"))
    args = parser.parse_args()
    evidence = args.research / "evidence/linux"
    camps = json.loads((evidence / "game-barbarian.json").read_text())["fixtures"]
    cities = json.loads((evidence / "game-free-cities.json").read_text())["fixtures"]
    for camp, city, label in zip(camps, cities, ("benchmark", "captured"), strict=True):
        compare(args.research / "artifacts", args.check, camp, city, label)
