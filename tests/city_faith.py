"""Re-evaluate checkpoint-203 city faith requirements from independent owner records."""

from collections import Counter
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

    # The tests compare identity only. Intern each definition hash consistently.
    ids = {0xffffffff: -1}

    def index(value):
        return ids.setdefault(value, len(ids))

    faith, players, cities = {}, {}, {}
    for line in trace.splitlines():
        if not any(tag in line for tag in (b'::Religion"', b'::Instance"')):
            continue
        row = json.loads(line)
        if row["event"] != "owner" or row["save"] != 1:
            continue
        kind, start = row["owner"], row["start"]
        if kind == "GameCore::Player::Religion":
            # PlayerReligionStream v20, variable-length belief yields and worship modifiers.
            version, belief, yields = struct.unpack_from("<I8xI12xI", data, start)
            pos = start + 32 + yields * 24
            worship, = struct.unpack_from("<I", data, pos)
            all_followers = data[pos + 4 + worship * 13 + 13]
            assert version == 20 and all_followers in (0, 1)
            faith[row["parent"]] = (index(belief), all_followers)
        elif kind == "GameCore::Player::Instance":
            version, player = struct.unpack_from("<Ii", data, start)
            assert version == 47
            players[player] = faith.pop(row["call"])
        elif kind == "GameCore::City::Religion":
            # CityStream v5 Religion and ReligionInCity rows.
            version, majority, size = struct.unpack_from("<III", data, start)
            assert version == 5 and row["end"] == start + 42 + 17 * size
            entries = []
            for i in range(size):
                v, religion, count = struct.unpack_from("<IIi", data, start + 12 + 17 * i)
                assert v == 5
                entries.extend((index(religion), count))
            faith[row["parent"]] = (index(majority), size, *entries)
        elif kind == "GameCore::City::Instance":
            version, city, player = struct.unpack_from("<II8xi", data, start)
            assert version == 51
            cities[player, city] = faith.pop(row["call"])
    assert len(players) == 43 and len(cities) == 245 and not faith

    pos = 73314286
    objects = {}
    for _ in range(10211):
        key, present, version, guid, child = struct.unpack_from("<iBB16sI", data, pos)
        kind, expected, layout, _ = ROWS[guid.hex()]
        assert (present, version, child) == (1, 1, expected)
        values = struct.unpack_from("<" + layout, data, pos + 26)
        if kind == "City":
            owner, city, subtype, value = values
            assert (subtype, value) == (0, 0)
            objects[key] = ("City", owner, city, *players[owner], *cities[owner, city])
        elif kind == "Belief":
            belief, founder, religion = values
            objects[key] = ("Belief", index(belief), founder, index(religion))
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
        if name in ("REQUIRES_CITY_FOLLOWS_PANTHEON", "REQUIRES_CITY_FOLLOWS_RELIGION"):
            rows.append((name, context, subject, state))
    assert pos == 74930233
    assert Counter((name, state) for name, _, _, state in rows) == {
        ("REQUIRES_CITY_FOLLOWS_PANTHEON", 0): 166, ("REQUIRES_CITY_FOLLOWS_PANTHEON", 1): 3019,
        ("REQUIRES_CITY_FOLLOWS_RELIGION", 0): 194, ("REQUIRES_CITY_FOLLOWS_RELIGION", 1): 1276}
    keys = sorted({key for _, a, b, _ in rows for key in (a, b)})
    assert len(keys) == 264
    manifest = [" ".join(map(str, (key, *objects[key]))) + "\n" for key in keys]
    manifest.extend(f"{name} {a} {b}\n" for name, a, b, _ in rows)
    database = artifacts / "linux-rules/mod-activation-xp2-constructor-final-1/gameplay.sqlite"
    result = subprocess.run([executable, "--archive", database], input="".join(manifest).encode(),
                            stdout=subprocess.PIPE, check=True)
    # No player has the minority benefit here. Compare each fresh Test against
    # the two independent identity fields, without assuming a current cache.
    assert all(not all_followers for _, all_followers in players.values())
    differences = []
    for (name, a, b, saved), current in zip(rows, result.stdout, strict=True):
        _, belief, founder, religion = objects[a]
        _, owner, city, pantheon, _, majority, *_ = objects[b]
        match = belief == pantheon if name.endswith("PANTHEON") else religion == majority
        assert current == (0 if match else 1), (name, a, b, current)
        if saved != current:
            differences.append((name, a, b, saved, current))
    print(label, "cached differences (name, context, subject, saved, fresh)", differences)
    print(f"{label} matched {len(rows) - len(differences)} of {len(rows)} computed city faith requirements")


if __name__ == "__main__":
    research = Path(os.environ.get("C6_RE_DIR", Path(__file__).resolve().parents[2] / "c6-re"))
    fixtures = json.loads((research / "evidence/linux/city-wire.json").read_text())["fixtures"]
    for label, fixture in zip(("benchmark", "captured"), fixtures, strict=True):
        compare(sys.argv[1], research, label, fixture)
