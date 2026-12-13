"""Check the inactive Heroes records in both offline checkpoint 203 owner traces."""

import argparse
import json
from pathlib import Path
import subprocess

from player_faith_stream import checked


def compare(root, check, fixture, name):
    digest = fixture["stream_sha256"]
    data = checked(root / "linux-game-load/canonical" / f"{digest}.bin.gz", digest)
    trace = checked(root / "linux-save-normalization/checkpoint-203-owners" /
                    f"trace-{name}-1.jsonl.gz", fixture["trace_sha256"])
    records = {}
    for line in trace.splitlines():
        if b'GameCore::Player::Heroes"' not in line:
            continue
        row = json.loads(line)
        if row["event"] == "owner" and row["save"] == 1 and row["owner"] == "GameCore::Player::Heroes":
            record = data[row["start"]:row["end"]]
            if row["parent"] in records or len(record) != 540:
                raise ValueError("unexpected Heroes record boundary")
            records[row["parent"]] = record
    if len(records) != 43:
        raise ValueError("unexpected player count")
    expected = b"".join(records.values())
    result = subprocess.check_output([check, "--archive"], input=expected)
    if result != expected:
        raise ValueError(f"Heroes stream mismatch in {name}")
    print(f"{name} matched {len(records)} components ({len(result)} bytes)")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("research", type=Path)
    parser.add_argument("--check", type=Path, default=Path("target/cpp/check_player_heroes_stream"))
    args = parser.parse_args()
    report = json.loads((args.research / "evidence/linux/player-religion.json").read_text())
    for capture, label in zip(report["fixtures"], ("benchmark", "captured"), strict=True):
        compare(args.research / "artifacts", args.check, capture, label)
