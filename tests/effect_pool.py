"""Replay both checkpoint-203 GameEffects pools against synthetic live owners."""

import argparse
import collections
import gzip
import hashlib
from pathlib import Path
import struct
import subprocess


# Native GUID bytes, object version, field layout and observed count.
ROWS = {
    "36bc606bae263a42bc40228a8c7b0d4d": ("Player", 2, "iii", 1543),
    "e25bd9c7e2483a4487496d91f929ceed": ("Game", 2, "ii", 1),
    "8497768fd13a5f4da556c721ef971760": ("City", 2, "iIii", 245),
    "11cb478e4f6d1444abc2466f311dd3c2": ("District", 2, "iIii", 2478),
    "4e578309b5c34543bf5a9f74845b6697": ("Belief", 1, "IiI", 40),
    "07c84619f8049a4889e68a7e1b9b3323": ("Governor", 1, "iIii", 73),
    "a32060a037e43547931143b62433ad67": ("Unit", 2, "iIii", 4476),
    "3a5eac1f78d71a45a7a211ea0c6e0e19": ("Improvement", 3, "iIhhIi", 1151),
    "1b0032a8117218458993bdd8a0b4d545": ("Emergency", 1, "iIi", 4),
    "846d10472ef51c4da8e8b91f4ea7f8d6": ("TradeRoute", 1, "hhIhhI", 159),
    "ab271269567cd94bb10a729d2b75669d": ("Alliance", 1, "iiI", 26),
    "de98c74cc925ea418aadaa5fc25fdcf7": ("Congress", 1, "", 1),
    "693155cebc1a9341971200e179548dea": ("Team", 1, "i", 14),
}


def replay(executable, data, requirements=False, effects=False):
    start, end = 73314265, 73741108
    assert struct.unpack_from("<I12sBI", data, start) == (12, b"GAME_EFFECTS", 4, 10211)
    counts = collections.Counter()
    bindings = set()
    pos, last = start + 21, 0
    for _ in range(10211):
        key, present, version, guid, body = struct.unpack_from("<iBB16sI", data, pos)
        name, expected, layout, _ = ROWS[guid.hex()]
        assert last < key and (present, version, body) == (1, 1, expected)
        last = key
        counts[name] += 1
        row = struct.unpack_from("<" + layout, data, pos + 26)
        pos += 26 + struct.calcsize("<" + layout)
        if name in ("City", "Unit", "District", "Governor"):
            bindings.add((name, *row[:2]))
        elif name == "Player":
            bindings.add((name, row[0]))
        elif name == "TradeRoute":
            assert row[1] == row[4] == 2
            bindings.add((name, row[0], row[2], row[3], row[5]))
        elif name == "Belief":
            bindings.add(("Belief", row[0]))
            bindings.add(("Religion", row[2]))
        elif name in ("Alliance", "Emergency", "Improvement"):
            bindings.add((name, row[2 if name == "Alliance" else 1]))
    assert counts == {name: count for name, _, _, count in ROWS.values()}
    assert pos == end and struct.unpack_from("<BI", data, end) == (3, 28304)
    manifest = "".join(" ".join(map(str, row)) + "\n" for row in sorted(bindings))
    if requirements or effects:
        names = set()
        pos += 5
        for _ in range(28304):
            length, = struct.unpack_from("<I", data, pos)
            pos += 4
            names.add(data[pos:pos + length])
            pos += length + 9
        assert len(names) == 157 and pos == 74930233 and data[pos] == 5
        if effects:
            # Of the 13608 rows only the Maori harvest effect has its
            # gameplay factory and resource manager bound in this check.
            assert struct.unpack_from("<BiI", data, pos) == (5, 66789, 2637)
            assert struct.unpack_from("<I", data, 75591611) == (13608,)
            assert data[76388427:76388443] == struct.pack("<I12s", 12, b"GAME_EFFECTS")
            owner = data[73314704:73314742]
            assert struct.unpack_from("<i", owner) == (348,)
            definition = data[74972597:74972701]
            assert b"TRAIT_MAORI_PREVENT_HARVEST" in definition
            modifier = data[75687217:75687251]
            assert struct.unpack_from("<iI", modifier) == (348, 173)
            assert struct.unpack_from("<i", modifier, 18) == (1152,)
            # Only the live player survives. Renumber definition 173 to 0.
            one = struct.pack("<I", 1)
            projected = (data[start:start + 17] + one + owner + struct.pack("<BI", 3, 0) +
                         data[pos:pos + 5] + one + definition + one + modifier[:4] + bytes(4) +
                         modifier[8:] + data[76388427:76388443])
            header = manifest.encode() + b"END\n" + b"\n".join(sorted(names)) + b"\n"
            for mode, record, expected in (
                ("--effects", data[start:76388443], data[start:pos] + projected),
                ("--harvest", projected, projected),
            ):
                result = subprocess.run([executable, mode], check=True, stdout=subprocess.PIPE,
                                        input=header + record + b"!", timeout=300)
                if result.stdout != expected:
                    raise ValueError(f"{mode} output differs")
            print(f"Read {76388443 - start} bytes, matched {pos - start} bytes before attachment, "
                  f"round-tripped {len(projected)} bytes for the restored harvest ban")
            return
        result = subprocess.run([executable, "--requirements"], check=True, stdout=subprocess.PIPE,
                                input=manifest.encode() + b"END\n" + b"\n".join(sorted(names)) + b"\n" +
                                data[start:pos + 1])
        if result.stdout != data[end:pos]:
            raise ValueError("captured requirement stream differs")
        print(f"28304 requirements, {pos - end} bytes, 157 definition IDs")
        return
    result = subprocess.run([executable, "--pool"], check=True, stdout=subprocess.PIPE,
                            input=manifest.encode() + b"END\n" + data[start:end + 5])
    if result.stdout != data[start:end]:
        diff = next((i for i, (a, b) in enumerate(zip(result.stdout, data[start:end])) if a != b),
                    min(len(result.stdout), end - start))
        raise ValueError(f"first object pool difference at {start + diff}")
    print(f"10211 typed objects, {end - start} bytes, last ID {last}")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("executable", type=Path)
    parser.add_argument("research", type=Path)
    parser.add_argument("--requirements", action="store_true")
    parser.add_argument("--effects", action="store_true")
    args = parser.parse_args()
    for digest in ("ff31f4c543e073e13080f456eb9698467c06a13509570558fb3ba5b31e89d884",
                   "85d858efc7f3bd405a3f2349c596d3cab8d36fbd04e8efbf1cdfe9cce40e87a8"):
        path = args.research / "artifacts/linux-game-load/canonical" / f"{digest}.bin.gz"
        data = gzip.decompress(path.read_bytes())
        if hashlib.sha256(data).hexdigest() != digest:
            raise ValueError(f"unexpected canonical stream {path}")
        replay(args.executable, data, args.requirements, args.effects)
