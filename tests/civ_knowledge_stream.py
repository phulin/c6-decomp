"""Compare XP2 v7 civilization knowledge across both checkpoint-203 saves."""
import json
import os
from pathlib import Path
import struct
import subprocess
import sys

from player_faith_stream import checked, unpack


def knowledge(data, trace, *, full_targets=False):
    targets = {}
    trades = {}
    for line in trace.splitlines():
        if b'"GameCore::AI::Targets"' not in line and b'"GameCore::AI::TradeKnowledge"' not in line:
            continue
        row = json.loads(line)
        if row["event"] != "owner" or row["save"] != 1:
            continue
        if row["owner"] == "GameCore::AI::Targets":
            targets[row["call"]] = row
        elif row["owner"] == "GameCore::AI::TradeKnowledge":
            trades[row["parent"]] = row
    assert len(targets) == len(trades) == 43
    catalogs = {}
    religions = set()
    records = bytearray()
    cities = defenses = great_works = 0
    for key, owner in targets.items():
        # Targets v4 begins with owner and a definition-indexed bool array plus one byte.
        base = owner["start"]
        assert unpack(data, base) == 4
        start = base + 13 + 5 * unpack(data, base + 8)
        assert unpack(data, start) == 7, (base, start, data[start-8:start+30].hex())
        p = start + 12

        def table(name, stride=8):
            nonlocal p
            count = unpack(data, p)
            assert count < 1000
            if name not in catalogs:
                catalogs[name] = [unpack(data, p + 4 + stride * i) for i in range(count)]
            assert count == len(catalogs[name])
            p += 4 + stride * count

        for _ in range(unpack(data, start + 8)):
            assert unpack(data, p) == 7, (key, p)
            cities += 1
            religions.add(unpack(data, p + 35))
            n = unpack(data, p + 51)
            defenses += n
            p += 55 + 36 * n
            table("yield")
            table("building", 5)
            table("building", 5)
            table("district")
            n = unpack(data, p)
            great_works += n
            p += 4 + 4 * n
            table("resource")
        p += 4 + 20 * unpack(data, p)
        assert unpack(data, p) == 64
        p += 4 + 64 * 12
        table("unit")
        assert unpack(data, p) == 64
        p = trades[key]["end"]
        table("yield")
        table("yield")
        assert p <= owner["end"]
        records += data[base:owner["end"]] if full_targets else data[start:p]
    catalogs["religion"] = sorted(religions - {0xFFFFFFFF})
    metadata = bytearray()
    for name in ("yield", "building", "district", "resource", "unit", "religion"):
        rows = catalogs[name]
        metadata += struct.pack(f"<{len(rows) + 1}I", len(rows), *rows)
    assert (cities, defenses, great_works) == (4254, 6513, 2080)
    return metadata, records


def compare(root, fixture, name, executable):
    digest = fixture["stream_sha256"]
    data = checked(root / "linux-game-load/canonical" / f"{digest}.bin.gz", digest)
    trace = checked(root / "linux-save-normalization/checkpoint-203-owners" /
                    f"trace-{name}-1.jsonl.gz", fixture["trace_sha256"])
    metadata, records = knowledge(data, trace)
    restored = subprocess.check_output([executable, "--archive"], input=metadata + records)
    if restored != records:
        raise ValueError(f"knowledge bytes differ in {name}")
    print(f"{name} matched 43 knowledge records ({len(records)} bytes)")


if __name__ == "__main__":
    research = Path(os.environ.get("C6_RE_DIR", Path(__file__).resolve().parents[2] / "c6-re"))
    report = json.loads((research / "evidence/linux/player-religion.json").read_text())
    for fixture, name in zip(report["fixtures"], ("benchmark", "captured"), strict=True):
        compare(research / "artifacts", fixture, name, sys.argv[1])
