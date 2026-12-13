"""Check XP2 player trade conversions and round trips against private saves."""

import argparse
import gzip
import hashlib
import json
from pathlib import Path
import struct
import subprocess


def current(root, fixture, name):
    digest = fixture["uncompressed_sha256"]
    data = gzip.decompress((root / "linux-game-load/canonical" / f"{digest}.bin.gz").read_bytes())
    if hashlib.sha256(data).hexdigest() != digest:
        raise ValueError(f"unexpected canonical save for {name}")
    trace = root / "linux-save-normalization/checkpoint-203-owners" / f"trace-{name}-1.jsonl.gz"
    records = {}
    with gzip.open(trace) as lines:
        for line in lines:
            if b'"GameCore::Player::Trade"' not in line:
                continue
            row = json.loads(line)
            if row["event"] == "owner" and row["save"] == 1:
                record = data[row["start"]:row["end"]]
                version, owner = struct.unpack_from("<ii", record)
                if version != 35 or len(record) != 15584 or owner in records:
                    raise ValueError(f"unexpected trade record for {owner}")
                records[owner] = record
    if list(records) != [*range(41), 62, 63]:
        raise ValueError(f"unexpected players in {name}")
    return records


def historical(root, owners):
    data = (root / "saves/xp2-gamecore-stream.bin").read_bytes()
    if hashlib.sha256(data).hexdigest() != "a66736f0423e9a59b11c77b1879b471d936fe3887342df5008940f763dbcc5aa":
        raise ValueError("unexpected historical save")
    records = {}
    # Each v22 body begins with 12 words before the first yield count and
    # ends at the v12 GreatPeoplePoints header for the same owner.
    pos = 0
    while (pos := data.find(struct.pack("<I", 22), pos)) != -1:
        owner = struct.unpack_from("<i", data, pos + 4)[0]
        end = pos + 12696
        if (owner in owners and data[pos+48:pos+56] == owners[owner][204:212]
                and data[end:end+8] == struct.pack("<ii", 12, owner)):
            if owner in records:
                raise ValueError(f"ambiguous historical trade record for {owner}")
            records[owner] = data[pos:end]
        pos += 1
    if list(records) != list(owners):
        raise ValueError("unexpected historical trade owners")
    return records


def check(root, executable):
    outputs = json.loads((root / "linux-game-load/canonical/manifest.json").read_text())["canonical_outputs"]
    benchmark = current(root, outputs[0], "benchmark")
    captured = current(root, outputs[1], "captured")
    previous = historical(root, benchmark)
    data = b"".join(record for group in (benchmark, captured, previous) for record in group.values())
    subprocess.run([executable, "--archive"], input=data, check=True)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("artifacts", type=Path)
    parser.add_argument("--check", type=Path, default=Path("target/cpp/check_player_trade_stream"))
    args = parser.parse_args()
    check(args.artifacts, args.check)
