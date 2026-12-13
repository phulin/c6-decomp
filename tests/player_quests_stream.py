"""Compare saved player quests and improvements with the two pinned XP2 captures."""

import argparse
import hashlib
import json
from pathlib import Path
import subprocess

from player_faith_stream import checked, unpack


def verify(records, report):
    digests = [hashlib.sha256(record).hexdigest() for record in records]
    digest = hashlib.sha256(json.dumps(digests, separators=(",", ":")).encode()).hexdigest()
    if (len(records) != report["records"] or sum(map(len, records)) != report["record_bytes"]
            or digest != report["ordered_record_digests_sha256"]):
        raise ValueError("component ranges differ from the XP2 research report")


def compare(root, check, quests, improvements, name):
    digest = quests["stream_sha256"]
    if digest != improvements["stream_sha256"] or quests["trace_sha256"] != improvements["trace_sha256"]:
        raise ValueError("inconsistent reports")
    data = checked(root / "linux-game-load/canonical" / f"{digest}.bin.gz", digest)
    trace = checked(root / "linux-save-normalization/checkpoint-203-owners" /
                    f"trace-{name}-1.jsonl.gz", quests["trace_sha256"])
    # Only Quests has an owner cut. Use the observed first-player gap for
    # these two fixtures, then verify all ordered record hashes independently.
    gap = improvements["first_observed_range"][0] - quests["first_observed_range"][1]
    parents, keys, owners, plots = {}, [], [], []
    for line in trace.splitlines():
        if b'GameCore::Player::Quests"' not in line and b'GameCore::Player::Instance"' not in line:
            continue
        row = json.loads(line)
        if row["event"] != "owner" or row["save"] != 1:
            continue
        if row["owner"] == "GameCore::Player::Instance":
            # Player 47 stores ID at +4 and WasEverAlive at +77.
            offset = row["start"]
            if unpack(data, offset) != 47:
                raise ValueError("unexpected player prefix")
            parents[row["call"]] = data[offset+4:offset+8] + data[offset+77:offset+78]
            continue
        keys.append(row["parent"])
        owners.append(data[row["start"]:row["end"]])
        start = row["end"] + gap
        plots.append(data[start:start + 12 + 4 * unpack(data, start + 4)])
    verify(owners, quests)
    verify(plots, improvements)
    pairs = list(zip(owners, plots, strict=True))
    metadata = b"".join(parents[key] + owner + record
                        for key, (owner, record) in zip(keys, pairs, strict=True))
    expected = b"".join(owner + record for owner, record in pairs)
    result = subprocess.check_output([check, "--archive"], input=metadata)
    if result != expected:
        raise ValueError(f"player stream mismatch in {name}")
    print(f"{name} matched {2 * len(pairs)} components ({len(result)} bytes)")

    if name == "benchmark":
        # Independent player-zero boundaries from linux-player38-post-stats.md.
        old = (root / "saves/xp2-gamecore-stream.bin").read_bytes()
        if hashlib.sha256(old).hexdigest() != "a66736f0423e9a59b11c77b1879b471d936fe3887342df5008940f763dbcc5aa":
            raise ValueError("unexpected historical save")
        previous = old[5124143:5124151] + old[5124175:5124815]
        actual = subprocess.check_output([check, "--archive"], input=parents[keys[0]] + previous)
        if previous != actual or actual != owners[0] + plots[0]:
            raise ValueError("historical components differ")
        print(f"historical player zero matched 2 components ({len(actual)} bytes)")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("research", type=Path)
    parser.add_argument("--check", type=Path, default=Path("target/cpp/check_player_quests_stream"))
    args = parser.parse_args()
    evidence = args.research / "evidence/linux"
    q = json.loads((evidence / "player-quests.json").read_text())
    i = json.loads((evidence / "player-improvements.json").read_text())
    for first, second, label in zip(q["fixtures"], i["fixtures"], ("benchmark", "captured"), strict=True):
        compare(args.research / "artifacts", args.check, first, second, label)
