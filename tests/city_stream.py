"""Compare current city building components and adjacency rows from XP2 owner traces."""

import argparse
import json
from pathlib import Path
import struct
import subprocess

from player_faith_stream import checked, unpack


def adjacency(city):
    # City v51 up to the first yield array, then 13 such arrays and
    # happiness, terrain, valid terrain and terrain class lists.
    if unpack(city, 0) != 51:
        raise ValueError("expected city v51")
    cursor = 333
    for width in [8] * 13 + [20, 16, 8, 12]:
        cursor += 4 + width * unpack(city, cursor)
    cursor += 8  # Project and housing.
    count = unpack(city, cursor)
    cursor += 4
    for _ in range(count):
        if unpack(city, cursor) != 51:
            raise ValueError("expected adjacency v51")
        end = cursor + 42 + unpack(city, cursor + 38)
        yield city[cursor:end]
        cursor = end


def compare(root, check, fixture, name):
    digest = fixture["stream_sha256"]
    data = checked(root / "linux-game-load/canonical" / f"{digest}.bin.gz", digest)
    trace = checked(root / "linux-save-normalization/checkpoint-203-owners" /
                    f"trace-{name}-1.jsonl.gz", fixture["trace_sha256"])
    buildings, bonuses = [], []
    for line in trace.splitlines():
        if b'GameCore::City::Buildings"' not in line and b'GameCore::City::Instance"' not in line:
            continue
        row = json.loads(line)
        if row["event"] != "owner" or row["save"] != 1:
            continue
        record = data[row["start"]:row["end"]]
        if row["owner"] == "GameCore::City::Buildings":
            buildings.append(record)
        else:
            bonuses.extend(adjacency(record))
    if len(buildings) != 245 or len(bonuses) != 178:
        raise ValueError("unexpected city record counts")

    # Building arrays use definition order. Scalar references only need
    # consistent synthetic ordinals, derived from the observed hashes.
    types = [unpack(buildings[0], 8 + 6 * i) for i in range(unpack(buildings[0], 4))]
    catalogs = [types]
    for offset in (4, 8, 12):
        catalogs.append(sorted({unpack(row, offset) for row in bonuses} - {0xffffffff}))
    payload = bytearray()
    for rows in catalogs:
        payload.extend(struct.pack(f"<{len(rows) + 1}I", len(rows), *rows))
    for records in (buildings, bonuses):
        payload.extend(struct.pack("<I", len(records)))
        for record in records:
            payload.extend(struct.pack("<I", len(record)))
            payload.extend(record)
    subprocess.run([check, "--checkpoint"], input=payload, check=True)
    print(f"{name} matched {len(buildings)} building components ({sum(map(len, buildings))} bytes) "
          f"and {len(bonuses)} dynamic rows ({sum(map(len, bonuses))} bytes)")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("research", type=Path)
    parser.add_argument("--check", type=Path, default=Path("target/cpp/check_city_stream"))
    args = parser.parse_args()
    report = json.loads((args.research / "evidence/linux/city-wire.json").read_text())
    for fixture, label in zip(report["fixtures"], ("benchmark", "captured"), strict=True):
        compare(args.research / "artifacts", args.check, fixture, label)
