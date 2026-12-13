"""Compare supported fields of attributed Linux XP2 unit streams without an engine."""
import json
import os
from pathlib import Path
import struct
import subprocess
import sys

ROOT = Path(os.environ.get("C6_RE_DIR", Path(__file__).resolve().parents[2] / "c6-re"))
ACTIONS = (
    "linux-granary-growth/native-1/action",
    "linux-small-farm/frozen-4d596a91/source/artifacts/native-small-farm-2/action",
    "linux-small-builder-last-charge/frozen-8cb1a7a1/source/artifacts/native-small-builder-last-charge-1/action",
    "linux-unit-move-to/frozen-cd5a97f/source/artifacts/native-small-skip-turn-2/action",
    "linux-small-move-turn/frozen-fd5e0ea3/source/artifacts/native-small-move-turn-1/action",
    "linux-iron-mine-stockpile/native-2/action",
)


def comparison(row, body):
    # Recover collection order from dense hash arrays. The metadata identifies
    # the runtime unit type and domain independently of this record.
    def word(offset):
        return struct.unpack_from("<I", body, offset)[0]

    assert len(body) == row["bytes"] and word(0) == 28
    assert word(4) == row["id"] and word(40) == row["owner"] and word(49) == row["formation_id"]
    assert word(176) == 28 and word(311) == 8
    skipped = [(176, 311)]
    cursor = 365 + word(361) * 8

    def array(width):
        nonlocal cursor
        n = word(cursor)
        cursor += 4
        values = [word(cursor + i * (width + 4)) for i in range(n)]
        cursor += n * (width + 4)
        return [n, *values]

    abilities = array(4)
    terrain = array(1)
    assert array(1) == terrain
    features = array(1)
    classes = array(4)
    assert array(4) == classes
    array(1)
    array(1)
    assert word(cursor) == 7
    cursor += 26
    promotions = array(1)
    cursor += 4 + word(cursor) + 5
    assert word(cursor) == 1 and word(cursor + 16) == 8
    cursor += 16 + 56
    cursor += 4 + word(cursor) * 12 + 4
    assert word(cursor) == 10
    start = cursor
    cursor += 50
    for width in (4, 0, 4, 4, 4, 4):
        array(width)
    skipped.append((start, cursor))
    assert word(cursor) == 2 and word(cursor + 40) == 4
    cursor += 40 + 22
    assert word(cursor) == 7 and word(cursor + 4) == word(cursor + 8) == 0
    skipped.append((cursor, cursor + 70))
    cursor += 70
    assert word(cursor) == word(cursor + 4) == 0
    skipped.append((cursor, cursor + 8))
    cursor += 8
    assert word(cursor) == 1
    queued = word(cursor + 4)
    cursor += 8
    for _ in range(queued):
        assert word(cursor + 4) == 2
        if word(cursor) == 0x580f2f68:
            cursor += 44
        else:
            assert word(cursor + 28) == 0
            cursor += 32
    operations = array(1)
    assert word(cursor) == 5
    cursor += 16
    assert word(cursor) in (0, 0x80000001)
    assert cursor + (30 if word(cursor) else 4) == len(body)

    meta = [row["owner"], row["id"], row["native_definition_index"], word(8),
            row["native_domain"], row["formation_id"], word(77), word(89), queued, bool(word(cursor)),
            *abilities, *terrain, *features, *classes, *promotions, *operations]
    expected = bytearray(body)
    for start, stop in skipped:
        meta.extend([start, stop - start])
    for start, stop in reversed(skipped):
        del expected[start:stop]
    return struct.pack(f"<{len(meta)}I", *meta) + body, expected, queued


def compare(executable):
    total = supported = queues = count = 0
    for action in ACTIONS:
        directory = ROOT / "artifacts" / action
        for phase in ("before", "after"):
            rows = (directory / f"{phase}-components.jsonl").read_text().splitlines()
            for row in map(json.loads, rows):
                if row["kind"] != "unit":
                    continue
                path = directory / row["file"]
                body = path.read_bytes()
                payload, expected, queued = comparison(row, body)
                result = subprocess.check_output([executable, "--captured"], input=payload)
                if result != expected:
                    offset = next((i for i, pair in enumerate(zip(result, expected))
                                       if pair[0] != pair[1]), min(len(result), len(expected)))
                    raise ValueError(f"{path} differs at compared byte {offset}")
                total += len(body)
                supported += len(expected)
                queues += queued
                count += 1
    print(f"{count} units, {queues} queued nodes, {supported} of {total} bytes compared")


if __name__ == "__main__":
    compare(sys.argv[1])
