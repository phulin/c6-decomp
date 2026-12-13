"""Offline comparison of XP2 player espionage records and v15 migration."""

import argparse
import gzip
import hashlib
import json
from pathlib import Path
import struct
import subprocess


def checked(path, digest):
    data = path.read_bytes()
    if path.suffix == ".gz":
        data = gzip.decompress(data)
    if hashlib.sha256(data).hexdigest() != digest:
        raise ValueError(f"unexpected archive identity for {path}")
    return data


def catalogs(records):
    # Gather only the referenced hashes. The synthetic indices exercise type
    # round trips independently of the original game's definition load order.
    promotions, operations = set(), set()
    counts = [0] * 6
    for data in records:
        words = struct.unpack(f"<{len(data) // 4}I", data)
        assert words[0] == 17
        offset = 2
        for kind in range(6):
            if kind == 3:
                offset += 3
            count = words[offset]
            counts[kind] += count
            offset += 1
            for _ in range(count):
                assert words[offset] == 17
                if kind == 0:
                    promotions.add(words[offset + 5])
                    n = words[offset + 6]
                    promotions.update(words[offset + 7:offset + 7 + n])
                    offset += 7 + n
                elif kind == 1:
                    n = words[offset + 10]
                    promotions.update(words[offset + 11:offset + 11 + n])
                    offset += 12 + n
                else:
                    if kind == 3:
                        operations.add(words[offset + 2])
                    offset += (4, 11, 4, 3)[kind - 2]
        assert offset == len(words)
    metadata = bytearray()
    for table in (promotions, operations):
        keys = sorted(table - {0xFFFFFFFF})
        metadata += struct.pack(f"<{len(keys) + 1}I", len(keys), *keys)
    return metadata, counts


def historical(root, records):
    old = checked(root / "saves/xp2-gamecore-stream.bin",
                  "a66736f0423e9a59b11c77b1879b471d936fe3887342df5008940f763dbcc5aa")
    # The old stream lacks the two empty yield lists. Infer cuts in player
    # order using the initial capacity, prisoner count and following Religion
    # version. Only the first cut has a separately recorded offset.
    cursor = 0
    version = struct.pack("<I", 15)
    for i, current in enumerate(records):
        assert current[-8:] == bytes(8)
        size = len(current) - 8
        prefix = version + current[4:12]
        while True:
            start = old.find(prefix, cursor)
            if start < 0:
                raise ValueError(f"missing historical player {i}")
            end = start + size
            cursor = start + 1
            if old[end:end + 4] == version:
                break
        if i == 0:
            assert (start, end) == (4952038, 4952530)
        cursor = end
        yield old[start:end]


def compare(root, check, fixture, label):
    digest = fixture["stream_sha256"]
    data = checked(root / "linux-game-load/canonical" / f"{digest}.bin.gz", digest)
    trace = checked(root / "linux-save-normalization/checkpoint-203-owners" /
                    f"trace-{label}-1.jsonl.gz", fixture["trace_sha256"])
    records = []
    for line in trace.splitlines():
        if b'GameCore::Player::Espionage"' in line:
            row = json.loads(line)
            if row["event"] == "owner" and row["save"] == 1:
                records.append(data[row["start"]:row["end"]])
    expected = b"".join(records)
    assert (len(records), len(expected)) == (fixture["records"], fixture["record_bytes"])
    metadata, counts = catalogs(records)
    if subprocess.check_output([check, "--archive"], input=metadata + expected) != expected:
        raise ValueError(f"espionage mismatch in {label}")
    print(f"{label} matched {len(records)} components ({len(expected)} bytes), list counts {counts}")
    if label == "benchmark":
        previous = b"".join(historical(root, records))
        if subprocess.check_output([check, "--archive"], input=metadata + previous) != expected:
            raise ValueError("historical conversion differs")
        print(f"v15 converted {len(previous)} bytes to {len(expected)} matching bytes")
    return expected


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("research", type=Path)
    parser.add_argument("--check", type=Path, default=Path("target/cpp/check_player_spy_stream"))
    args = parser.parse_args()
    report = json.loads((args.research / "evidence/linux/player-espionage.json").read_text())
    outputs = [compare(args.research / "artifacts", args.check, fixture, label)
               for fixture, label in zip(report["fixtures"], ("benchmark", "captured"), strict=True)]
    assert outputs[0] == outputs[1]
