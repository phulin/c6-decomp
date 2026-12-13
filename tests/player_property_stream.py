"""Compare both complete sets of archived Linux XP2 Player v47 tails."""

import argparse
import json
from pathlib import Path
import struct
import subprocess

from player_faith_stream import checked


def compare(root, check, fixture, name):
    digest = fixture["stream_sha256"]
    data = checked(root / "linux-game-load/canonical" / f"{digest}.bin.gz", digest)
    trace = checked(root / "linux-save-normalization/checkpoint-203-owners" /
                    f"trace-{name}-1.jsonl.gz", fixture["trace_sha256"])
    starts, ends = {}, {}
    for line in trace.splitlines():
        if b'"GameCore::Player::Instance"' not in line and b'BehaviorTree::Manager"' not in line:
            continue
        row = json.loads(line)
        if row["event"] != "owner" or row["save"] != 1:
            continue
        if row["owner"] == "GameCore::Player::Instance":
            ends[row["call"]] = row["end"]
        elif row["owner"].endswith("BehaviorTree::Manager"):
            starts[row["parent"]] = row["end"]
    if len(starts) != 43 or starts.keys() != ends.keys():
        raise ValueError("unexpected player boundaries")
    # Reconstruct only the three needed catalogs from observed hashes.
    agendas = {}
    tables = {}
    tails = []
    for owner, start in starts.items():
        tail = data[start:ends[owner]]
        cursor = 0
        for i, width in enumerate((4, 4, 4, 4, 4, 8, 13, 16, 4, 0, 8, 4, 4, 4, 4)):
            count, = struct.unpack_from("<I", tail, cursor)
            cursor += 4
            if i in (0, 5, 10):
                keys = [struct.unpack_from("<I", tail, cursor + j * width)[0] for j in range(count)]
                if i == 0:
                    agendas.update(dict.fromkeys(key for key in keys if key != 0xffffffff))
                elif tables.setdefault(i, keys) != keys:
                    raise ValueError("inconsistent project or improvement catalog")
            if i in (2, 3, 6, 7, 9, 11) and count:
                raise ValueError("unexpected saved list or nonempty property map")
            cursor += width * count
        if cursor != len(tail):
            raise ValueError("unexpected tail size")
        tails.append(tail)

    payload = b"".join(struct.pack(f"<{len(rows)+1}I", len(rows), *rows)
                       for rows in (agendas, tables[5], tables[10]))
    payload += b"".join(struct.pack("<I", len(tail)) + tail for tail in tails)
    result = subprocess.check_output([check, "--archive"], input=payload)
    if result != b"".join(tails):
        raise ValueError(f"player tail mismatch in {name}")
    print(f"{name} matched {len(tails)} player tails ({len(result)} bytes, empty properties)")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("research", type=Path)
    parser.add_argument("--check", type=Path, default=Path("target/cpp/check_player_property_stream"))
    args = parser.parse_args()
    report = json.loads((args.research / "evidence/linux/player-religion.json").read_text())
    for capture, label in zip(report["fixtures"], ("benchmark", "captured"), strict=True):
        compare(args.research / "artifacts", args.check, capture, label)
