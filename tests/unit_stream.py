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


def comparison(row, body, roster=None, offset=0):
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
    cursor += 50
    yields = array(4)
    array(0)  # Ordered concert plots.
    districts = array(4)
    improvements = array(4)
    assert array(4) == districts
    assert array(4) == improvements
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
            *abilities, *terrain, *features, *classes, *promotions, *yields, *districts, *improvements, *operations]
    if roster is not None:
        roster["units"].extend(meta[1:10])
        if "tables" in roster:
            assert roster["tables"] == meta[10:]
        else:
            roster["tables"] = meta[10:]
        roster["skipped"].extend((offset + a, offset + b) for a, b in skipped)
    expected = bytearray(body)
    for start, stop in skipped:
        meta.extend([start, stop - start])
    for start, stop in reversed(skipped):
        del expected[start:stop]
    return struct.pack(f"<{len(meta)}I", *meta) + body, expected, queued


def player_comparison(directory, row, units):
    # Locate the embedded manager by its unique version/table/index-width
    # triple. Check the live entries against independent manifest cuts.
    data = (directory / row["file"]).read_bytes()
    key = struct.pack("<III", 22, 65537, 16)
    assert data.count(key) == 1
    body = data[data.index(key):]
    cursor = 16
    roster = {"units": [], "skipped": []}

    def word():
        nonlocal cursor
        cursor += 4
        return struct.unpack_from("<I", body, cursor - 4)[0]

    def array(width=4):
        nonlocal cursor
        result = []
        for _ in range(word()):
            result.append(word())
            cursor += width
        return result

    assert word() == len(units)
    for unit in units:
        child = (directory / unit["file"]).read_bytes()
        assert word() == unit["slot"] and child == body[cursor:cursor + len(child)]
        comparison(unit, child, roster, cursor)
        cursor += len(child)
    serial, free = word(), word()
    cursor += 8 + 4 * free
    hashes = array()
    assert array() == array() == hashes
    classes = array()
    assert array(1) == hashes
    cursor += 3
    assert word() == 0  # no district grants
    array(0)
    array(0)
    word()
    assert array() == hashes
    cursor += 12
    selections = []
    for _ in range(word()):
        assert word() == 22
        selections.append(word())
        word()
    assert word() == word() == word() == 0
    civics = sorted({word() for _ in range(4)} - {0xffffffff})
    techs = sorted({word() for _ in range(4)} - {0xffffffff})
    cursor += 44
    assert array() == hashes
    resources = array()
    end = cursor
    assert word() == 2  # Player.Eras follows
    tables = roster.get("tables", [0, 0, 0, 0, len(selections), *selections, 0, 0, 0, 0])
    meta = [row["owner"], len(units), serial, *roster["units"], *tables]
    for values in (hashes, classes, civics, techs, resources):
        meta.extend([len(values), *values])
    expected = bytearray(body[:end])
    for start, stop in roster["skipped"]:
        meta.extend([start, stop - start])
    for start, stop in reversed(roster["skipped"]):
        del expected[start:stop]
    return struct.pack(f"<{len(meta)}I", *meta) + body[:end], expected, end


def compare(executable):
    total = supported = queues = count = 0
    players = roster_bytes = roster_compared = 0
    for action in ACTIONS:
        directory = ROOT / "artifacts" / action
        for phase in ("before", "after"):
            rows = (directory / f"{phase}-components.jsonl").read_text().splitlines()
            records = list(map(json.loads, rows))
            for row in records:
                if row["kind"] == "player":
                    units = [u for u in records if u["kind"] == "unit" and u["owner"] == row["owner"]]
                    payload, expected, size = player_comparison(directory, row, units)
                    result = subprocess.check_output([executable, "--captured-player"], input=payload)
                    if result != expected:
                        raise ValueError(f"{directory / row['file']} unit roster differs")
                    players += 1
                    roster_bytes += size
                    roster_compared += len(expected)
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
    print(f"{players} player unit records, {roster_compared} of {roster_bytes} bytes compared")
    print(f"{count} units, {queues} queued nodes, {supported} of {total} bytes compared")


if __name__ == "__main__":
    compare(sys.argv[1])
