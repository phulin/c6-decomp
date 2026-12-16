"""Compare XP2 batch 8258 graph streams, conditional on the inferred first RNG draw."""

from hashlib import sha256
import os
from pathlib import Path
import sqlite3
import struct
import subprocess
import sys

ROOT = Path(os.environ.get("C6_RE_DIR", Path(__file__).resolve().parents[2] / "c6-re"))
CAPTURE = ROOT / "artifacts/linux-research-batch/frozen-6321bbe/source/artifacts/native-research-batch-1"


def verified(path, digest):
    data = (CAPTURE / path).read_bytes()
    if sha256(data).hexdigest() != digest:
        raise ValueError(f"unexpected batch 8258 file {path}")
    return data


def definitions(db, table, name, short):
    rows = db.execute(f"""SELECT {name}Type, Cost, Hash, EraType, Repeatable FROM {table}
                          JOIN Types ON Type = {name}Type ORDER BY {table}.rowid""").fetchall()
    eras = {key: i for i, (key,) in enumerate(db.execute("SELECT EraType FROM Eras ORDER BY rowid"))}
    index = {row[0]: i for i, row in enumerate(rows)}
    extensions = {key: (hidden, random) for key, hidden, random in db.execute(
        f"SELECT {name}Type, HiddenUntilPrereqComplete, RandomPrereqs FROM {table}_XP2")}
    expected = []
    for key, cost, hash_value, era, repeat in rows:
        refs = [index[ref] for ref, in db.execute(
            f"SELECT Prereq{short} FROM {name}Prereqs WHERE {name}=? ORDER BY rowid", (key,))]
        options = [value for value, in db.execute(
            f"SELECT Cost FROM {name}RandomCosts WHERE {name}Type=? ORDER BY rowid", (key,))]
        expected.append([hash_value & 0xffffffff, eras[era], cost, repeat, *extensions.get(key, (0, 0)),
                         len(refs), len(options), *refs, *options])
    critical = ", Critical" if table == "Technologies" else ""
    columns = db.execute(f"""SELECT rowid, BarbarianFree, EmbarkAll, UITreeRow, {name}Type, EraType,
                             Name, AdvisorType, Description, EmbarkUnitType{critical}
                             FROM {table} ORDER BY rowid""")
    for i, (row_id, free, embark, tree, *values) in enumerate(columns):
        expected[i].extend([row_id, i, free, embark, int(tree is not None), tree or 0])
        if critical:
            expected[i].append(values.pop())
        for value in values:
            if value is None:
                expected[i].append(-1)
            else:
                raw = value.encode()
                expected[i].extend([len(raw), *raw])
    return expected, [row[2] for row in rows]


def compare(lines, definitions, hashes, stream, version, expected_rng):
    for i, expected in enumerate(definitions):
        actual = next(lines)
        if actual != expected:
            raise ValueError(f"definition {i} database {expected} C++ {actual}")
    if next(lines) != expected_rng:
        raise ValueError("unexpected draw count or seed under the assumed graph entry state")
    if struct.unpack_from("<ii", stream) != (version, len(hashes)):
        raise ValueError("unsupported graph header")
    index = {value: i for i, value in enumerate(hashes)}
    pos = 8
    for i in range(len(hashes)):
        node_version, key, active, cost, count = struct.unpack_from("<iiBii", stream, pos)
        pos += 17
        refs = struct.unpack_from(f"<{count}i", stream, pos)
        pos += count * 4
        expected = [index[key], active, cost, *(index[key] for key in refs)]
        actual = next(lines)
        if node_version != version or actual != expected:
            raise ValueError(f"node {i} native {expected} C++ {actual}")
    count, = struct.unpack_from("<i", stream, pos)
    order = struct.unpack_from(f"<{count}i", stream, pos + 4)
    if next(lines) != [index[key] for key in order]:
        raise ValueError("iteration order mismatch")


def compare_analysis(lines, kind, count, digest):
    # Linux XP2 stock Wet Duel fixture, sync seed 591941, at the initial ready marker.
    # Called Manager::InitializePostLoad directly on the live manager (0x21e1a90).
    # Each line is nodeID, previousNodeID, distanceCost, then preReqs in traversal order.
    actual = "".join(" ".join(map(str, next(lines))) + "\n" for _ in range(count))
    if sha256(actual.encode("ascii")).hexdigest() != digest:
        raise ValueError(f"{kind} analysis graph differs from the XP2 snapshot")


def main(executable):
    verified("rules/gameplay.sqlite", "c880adaedcfd6da7808302b3b76bb9cad7d3188b35ae78e780cff7b56e04477e")
    with sqlite3.connect(f"file:{CAPTURE}/rules/gameplay.sqlite?immutable=1", uri=True) as db:
        civics, civic_hashes = definitions(db, "Civics", "Civic", "Civic")
        techs, tech_hashes = definitions(db, "Technologies", "Technology", "Tech")
    # Gameplay seed 591941 after 30 draws. The capture only records a later endpoint.
    path = CAPTURE / "rules/gameplay.sqlite"
    output = subprocess.run([executable, "--archive", path], input="30 899892879", check=True,
                            text=True, stdout=subprocess.PIPE, timeout=300)
    repository = subprocess.run([executable, "--repository", path], input="30 899892879", check=True,
                                text=True, stdout=subprocess.PIPE, timeout=300)
    if repository.stdout != output.stdout:
        raise ValueError("repository and research adapter produced different definitions or graph states")
    lines = (list(map(int, row.split())) for row in output.stdout.splitlines())
    compare(lines, civics, civic_hashes, verified("action/before-game-culture.bin",
            "8e97cea7d41e371ab6970649d83ace696574f3c3d42c772e9d6346bcef23b5ee"), 6, [50, 1256531611])
    original = verified("action/before-game-techs.bin",
                        "620ac17f96188b1391156717a64fb993b47a087bc85ae09b277e516705cce367")
    compare(lines, techs, tech_hashes, original, 3, [75, 2369312128])
    compare_analysis(lines, "Technology", len(techs),
                     "76df69ac3f9a3005448d9fccdc113c98b4a0bbdff905a1dedb8318e208d9a58c")
    compare_analysis(lines, "Civic", len(civics),
                     "c7b82cde2bfaaeeb5a1a129a8fb4fdd745644514259010071bc80db868c690d9")
    print("Matched XP2 analysis nodes, predecessors, distances and ordered prerequisites for both graphs")
    result = subprocess.run([executable, "--tech-stream", path], input=original,
                            check=True, stdout=subprocess.PIPE, timeout=300)
    if result.stdout != original:
        raise ValueError("technology graph wire mismatch")
    print(f"Matched all {len(original)} bytes of the loaded and rewritten technology graph")
    if next(lines, None) is not None:
        raise ValueError("extra graph output")
    print("Matched 61 civic and 77 technology definitions and ordered graphs, assuming entry after draw 30")


if __name__ == "__main__":
    main(sys.argv[1])
