"""Compare computed native unit adjacency against both checkpoint-203 saves."""

from collections import Counter
import hashlib
import json
import os
from pathlib import Path
import struct
import subprocess
import sys

from effect_pool import ROWS
from player_faith_stream import checked


def compare(executable, research, label, fixture):
    artifacts = research / "artifacts"
    path = artifacts / "linux-game-load/canonical" / (fixture["stream_sha256"] + ".bin.gz")
    data = checked(path, fixture["stream_sha256"])
    trace = checked(artifacts / "linux-save-normalization/checkpoint-203-owners" /
                    f"trace-{label}-1.jsonl.gz", fixture["trace_sha256"])

    # UnitStream::Write v28 (0x2c22d00) carries coordinates before facing and owner.
    positions = {}
    for line in trace.splitlines():
        if b'"owner":"GameCore::Unit::Instance"' not in line:
            continue
        row = json.loads(line)
        if row["event"] == "owner" and row["save"] == 1:
            version, unit, x, y, owner = struct.unpack_from("<II20xii4xi", data, row["start"])
            assert version == 28 and (owner, unit) not in positions
            positions[owner, unit] = (x, y)
    assert len(positions) == 1262

    pos = 73314265
    assert struct.unpack_from("<I12sBI", data, pos) == (12, b"GAME_EFFECTS", 4, 10211)
    pos += 21
    units = {}
    for _ in range(10211):
        key, present, version, guid, child = struct.unpack_from("<iBB16sI", data, pos)
        kind, expected, layout, _ = ROWS[guid.hex()]
        assert (present, version, child) == (1, 1, expected)
        if kind == "Unit":
            units[key] = struct.unpack_from("<" + layout, data, pos + 26)
        pos += 26 + struct.calcsize("<" + layout)
    assert pos == 73741108 and struct.unpack_from("<BI", data, pos) == (3, 28304)
    pos += 5
    rows = []
    for _ in range(28304):
        size, = struct.unpack_from("<I", data, pos)
        pos += 4
        name = data[pos:pos + size].decode()
        pos += size
        context, subject, state = struct.unpack_from("<iiB", data, pos)
        pos += 9
        if name in ("ADJACENT_UNIT_REQUIREMENT", "AOE_REQUIRES_OWNER_ADJACENCY"):
            rows.append((name, context, subject, state))
    assert pos == 74930233
    assert Counter((name, state) for name, _, _, state in rows) == {
        ("ADJACENT_UNIT_REQUIREMENT", 0): 135, ("ADJACENT_UNIT_REQUIREMENT", 1): 4580,
        ("AOE_REQUIRES_OWNER_ADJACENCY", 0): 3, ("AOE_REQUIRES_OWNER_ADJACENCY", 1): 88}
    keys = sorted({key for _, a, b, _ in rows for key in (a, b)})
    assert len(keys) == 1199
    manifest = []
    for key in keys:
        owner, unit, subtype, value = units[key]
        x, y = positions[owner, unit]
        manifest.append(f"{key} {owner} {unit} {subtype} {value & 0xffffffff} {x} {y}\n")
    manifest.extend(f"{name} {a} {b}\n" for name, a, b, _ in rows)
    database = artifacts / "linux-rules/mod-activation-xp2-constructor-final-1/gameplay.sqlite"
    if hashlib.sha256(database.read_bytes()).hexdigest() != "c880adaedcfd6da7808302b3b76bb9cad7d3188b35ae78e780cff7b56e04477e":
        raise ValueError("unexpected gameplay catalog")
    result = subprocess.run([executable, database], input="".join(manifest).encode(),
                            stdout=subprocess.PIPE, check=True, timeout=300)
    assert result.stdout == bytes(state for _, _, _, state in rows)
    print(f"{label}: {len(rows)} computed states matched on {len(keys)} unit objects")


if __name__ == "__main__":
    research = Path(os.environ.get("C6_RE_DIR", Path(__file__).resolve().parents[2] / "c6-re"))
    fixtures = json.loads((research / "evidence/linux/city-wire.json").read_text())["fixtures"]
    for label, fixture in zip(("benchmark", "captured"), fixtures, strict=True):
        compare(sys.argv[1], research, label, fixture)
