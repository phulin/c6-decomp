"""Verify both player components offline against Linux XP2 owner traces."""

import argparse
import gzip
import hashlib
import json
from pathlib import Path
import struct
import subprocess


def unpack(data, offset):
    return struct.unpack_from("<I", data, offset)[0]


def keys(data, offset):
    return [unpack(data, offset + 4 + 8 * i) for i in range(unpack(data, offset))]


def checked(path, digest):
    data = gzip.decompress(path.read_bytes())
    if hashlib.sha256(data).hexdigest() != digest:
        raise ValueError(f"unexpected archive identity for {path}")
    return data


def compare(root, check, fixture, name):
    digest = fixture["stream_sha256"]
    data = checked(root / "linux-game-load/canonical" / f"{digest}.bin.gz", digest)
    trace = checked(root / "linux-save-normalization/checkpoint-203-owners" /
                    f"trace-{name}-1.jsonl.gz", fixture["trace_sha256"])
    players = {}
    for line in trace.splitlines():
        if b'GameCore::Player::Religion"' not in line and b'GameCore::Player::GreatPeoplePoints"' not in line:
            continue
        row = json.loads(line)
        if row["event"] == "owner" and row["save"] == 1:
            parts = players.setdefault(row["parent"], {})
            parts[row["owner"].split("::")[-1]] = data[row["start"]:row["end"]]

    # Use synthetic indices for scalar references, preserving table order for
    # indexed arrays. Only the first player supplies the three table catalogs.
    first = next(iter(players.values()))
    promotions = keys(first["Religion"], 110)
    classes = keys(first["GreatPeoplePoints"], 8)
    yields = keys(first["GreatPeoplePoints"], 246)
    assert (len(players), len(promotions), len(classes), len(yields)) == (43, 20, 9, 6)
    beliefs, districts, individuals = set(), set(), set()
    records, expected = bytearray(), bytearray()
    for parts in players.values():
        religion, points = parts["Religion"], parts["GreatPeoplePoints"]
        beliefs.add(unpack(religion, 12))
        districts.update(unpack(religion, 52 + 24 * i) for i in range(unpack(religion, 28)))
        individuals.add(unpack(religion, -108))
        records += points[4:8] + religion + points
        expected += religion + points
    metadata = bytearray()
    for rows in (beliefs, districts, individuals, promotions, classes, yields):
        if isinstance(rows, set):
            rows = sorted(rows - {0xFFFFFFFF})
        metadata += struct.pack(f"<{len(rows) + 1}I", len(rows), *rows)
    result = subprocess.check_output([check, "--archive"], input=metadata + records)
    if result != expected:
        raise ValueError(f"player stream mismatch in {name}")
    print(f"{name} matched {2 * len(players)} components ({len(result)} bytes)")

    if name == "benchmark":
        # Historical first-player cuts from player-religion15-raw-reader.json
        # and player38-points12-raw-reader.json. Re-emit at current versions.
        old = (root / "saves/xp2-gamecore-stream.bin").read_bytes()
        if hashlib.sha256(old).hexdigest() != "a66736f0423e9a59b11c77b1879b471d936fe3887342df5008940f763dbcc5aa":
            raise ValueError("unexpected historical save")
        previous = old[4952530:4952640] + old[5121856:5122290]
        current = subprocess.check_output([check, "--archive"], input=metadata + struct.pack("<I", 0) + previous)
        if current != first["Religion"] + first["GreatPeoplePoints"]:
            raise ValueError("historical first-player conversion differs")
        print(f"historical player zero converted {len(previous)} bytes to {len(current)} matching bytes")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("research", type=Path)
    parser.add_argument("--check", type=Path, default=Path("target/cpp/check_player_faith_stream"))
    args = parser.parse_args()
    report = json.loads((args.research / "evidence/linux/player-religion.json").read_text())
    for capture, label in zip(report["fixtures"], ("benchmark", "captured"), strict=True):
        compare(args.research / "artifacts", args.check, capture, label)
