"""Compare XP2 knowledge records inside all 43 Targets owners in each save."""

import json
import os
from pathlib import Path
import struct
import subprocess
import sys

from player_faith_stream import checked, keys, unpack


def compare(root, fixture, name, executable):
    digest = fixture["stream_sha256"]
    data = checked(root / "linux-game-load/canonical" / f"{digest}.bin.gz", digest)
    trace = checked(root / "linux-save-normalization/checkpoint-203-owners" /
                    f"trace-{name}-1.jsonl.gz", fixture["trace_sha256"])
    records = bytearray()
    units = None
    owners = 0
    for line in trace.splitlines():
        if b'"GameCore::AI::TradeKnowledge"' not in line:
            continue
        row = json.loads(line)
        if row.get("owner") != "GameCore::AI::TradeKnowledge" or row["save"] != 1:
            continue
        # The trace names TradeKnowledge. Locate the preceding 64-army array
        # by its first present v4 record and the observed 116-unit catalog.
        armies = data.rfind(struct.pack("<IIBI", 64, 4, 1, 116), row["start"] - 120000, row["start"])
        wars = armies - (4 + 64 * 17)
        hostile = wars - (4 + 116 * 8)
        players = hostile - (4 + 64 * 12)
        if armies < 0 or [unpack(data, p) for p in (players, hostile, wars)] != [64, 116, 64]:
            raise ValueError("unexpected knowledge counts")
        # At most three living camps in this checkpoint. Each camp is v1.
        starts = [players - 4 - 20 * n for n in range(4)
                  if unpack(data, players - 4 - 20 * n) == n
                  and all(unpack(data, players - 20 * i) == 1 for i in range(1, n + 1))]
        if len(starts) != 1:
            raise ValueError("ambiguous camp list boundary")
        if units is None:
            units = keys(data, hostile)
        records += data[starts[0]:row["end"]]
        owners += 1
    if owners != 43 or len(set(units)) != 116:
        raise ValueError("unexpected knowledge population")
    metadata = struct.pack("<116I", *units)
    restored = subprocess.check_output([executable, "--archive"], input=metadata + records)
    if restored != records:
        raise ValueError(f"knowledge bytes differ in {name}")
    print(f"{name} matched {owners} knowledge sections ({len(records)} bytes)")


if __name__ == "__main__":
    research = Path(os.environ.get("C6_RE_DIR", Path(__file__).resolve().parents[2] / "c6-re"))
    report = json.loads((research / "evidence/linux/player-religion.json").read_text())
    for fixture, name in zip(report["fixtures"], ("benchmark", "captured"), strict=True):
        compare(research / "artifacts", fixture, name, sys.argv[1])
