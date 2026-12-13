"""Compare player governor and loyalty records with the local Linux XP2 archives."""

import argparse
import gzip
import hashlib
import json
from pathlib import Path
import struct
import subprocess


def checked(path, expected):
    data = gzip.decompress(path.read_bytes())
    if hashlib.sha256(data).hexdigest() != expected:
        raise ValueError(f"unexpected archive identity for {path}")
    return data


def word(data, offset):
    return struct.unpack_from("<I", data, offset)[0]


def components(root, fixture, name):
    digest = fixture["stream_sha256"]
    data = checked(root / "linux-game-load/canonical" / f"{digest}.bin.gz", digest)
    trace = checked(root / "linux-save-normalization/checkpoint-203-owners" /
                    f"trace-{name}-1.jsonl.gz", fixture["trace_sha256"])
    # CulturalIdentity has a traced owner. Bound Governors backwards from that
    # cut using the independent list of observed lengths and container header.
    lengths = [size for size, _ in fixture["byte_item_caps"]]
    records = {}
    for line in trace.splitlines():
        if b'GameCore::Player::CulturalIdentity"' not in line:
            continue
        row = json.loads(line)
        if row["event"] != "owner" or row["save"] != 1:
            continue
        end = row["start"]
        starts = [end - n for n in lengths if word(data, end - n) == 6 and
                  struct.unpack_from("<II", data, end - n + 8) == (65537, 16)]
        if len(starts) != 1 or row["end"] - end != 60 or row["parent"] in records:
            raise ValueError(f"ambiguous governor boundary in {name}")
        if not records and [starts[0], end] != fixture["first_observed_range"]:
            raise ValueError("unexpected first governor record")
        records[row["parent"]] = data[starts[0]:end], data[end:row["end"]]
    if len(records) != 43 or sum(len(g) for g, _ in records.values()) != fixture["record_bytes"]:
        raise ValueError(f"unexpected player coverage in {name}")
    digests = [hashlib.sha256(g).hexdigest() for g, _ in records.values()]
    digest = hashlib.sha256(json.dumps(digests, separators=(",", ":")).encode()).hexdigest()
    if digest != fixture["ordered_record_digests_sha256"]:
        raise ValueError(f"governor record digests differ in {name}")
    return list(records.values())


def catalog(records):
    # Synthetic definition indices. Only the promotion array requires table
    # order, which the first instance supplies.
    types = set()
    promotions = None
    for data, _ in records:
        types.add(word(data, -8))
        offset = 24
        for _ in range(word(data, 20)):
            types.add(word(data, offset + 12))
            offset += 20 + word(data, offset + 16) + 78
            offset += 4 + 12 * word(data, offset)
            keys = [word(data, offset + 4 + 5 * i) for i in range(word(data, offset))]
            if promotions is None:
                promotions = keys
            if keys != promotions:
                raise ValueError("promotion order changed")
            offset += 4 + 5 * len(keys) + 1
            offset += 4 + 12 * word(data, offset)
        if offset + 16 + 4 * word(data, offset + 4) + 13 != len(data):
            raise ValueError("unexpected end of governor container")
    types.discard(0xFFFFFFFF)
    if (len(types), len(promotions)) != (8, 48):
        raise ValueError("unexpected definition tables")
    return b"".join(struct.pack(f"<{len(rows) + 1}I", len(rows), *rows)
                    for rows in (sorted(types), promotions))


def compare(root, check, fixture, name):
    records = components(root, fixture, name)
    metadata = catalog(records)
    expected = b"".join(g + p for g, p in records)
    result = subprocess.check_output([check, "--archive"], input=metadata + expected)
    if result != expected:
        raise ValueError(f"player stream mismatch in {name}")
    print(f"{name} matched {2 * len(records)} components ({len(result)} bytes)")
    if name == "benchmark":
        # Player zero cuts in player38-governor9-raw-reader.json and
        # player38-cultural6-raw-reader.json. The two components upgrade together.
        old = (root / "saves/xp2-gamecore-stream.bin").read_bytes()
        if hashlib.sha256(old).hexdigest() != "a66736f0423e9a59b11c77b1879b471d936fe3887342df5008940f763dbcc5aa":
            raise ValueError("unexpected historical save")
        previous = old[5124815:5127440]
        current = subprocess.check_output([check, "--archive"], input=metadata + previous)
        if current != b"".join(records[0]):
            raise ValueError("historical player zero conversion differs")
        print(f"historical player zero converted {len(previous)} bytes to {len(current)} matching bytes")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("research", type=Path)
    parser.add_argument("--check", type=Path, default=Path("target/cpp/check_player_governor_stream"))
    args = parser.parse_args()
    report = json.loads((args.research / "evidence/linux/player-governors.json").read_text())
    for capture, label in zip(report["fixtures"], ("benchmark", "captured"), strict=True):
        compare(args.research / "artifacts", args.check, capture, label)
