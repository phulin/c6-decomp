"""Compare XP2 player zero streams before and after archived progress and completion."""

from hashlib import sha256
import os
from pathlib import Path
import sqlite3
import struct
import subprocess
import sys
import zlib

ROOT = Path(os.environ.get("C6_RE_DIR", Path(__file__).resolve().parents[2] / "c6-re"))
SCIENCE = ROOT / "artifacts/linux-research-batch/frozen-6321bbe/source/artifacts/native-research-batch-1"
CULTURE = ROOT / "artifacts/linux-civic-batch/frozen-1693f89/source/artifacts/native-civic-batch-1"
CASES = (
    ("before", "8bfe7bf0342d52f161cd73c58e1652d3bef8bdf7d2ec9cff55f3a03e46224871",
     "b540fb86282bc75ca3a08c60a8bbbac7ffa911ee70e8bb131780bd1dee8964cf"),
    ("progress-after", "971113e05ac7250afdd30062ed630b37cee4e5bc9310b145646c575589725760",
     "e3c52c068c3a61c25fa392029b127ffd6a80bafe8a6f1d2a7c0ffc55b32d67d1"),
    ("completion-before", "7f29e7028068c89e693547db5c8f3d34bed5a337d93fa34b624930f0d2d9682d",
     "ccc0b4162cbb8c21a2c709493919cbffeabe5f2444be7a89338df85818a7d9a7"),
    ("after", "8d6b8983bebe1973bcc1e5e39dcf70b5687c728af22f937b5d04e15f7abc6406",
     "6c683fa54196d0a32b9764d419cb62fe7234935920fb17e32555ad22b9ab433b"),
)


def verified(path, digest):
    data = path.read_bytes()
    if sha256(data).hexdigest() != digest:
        raise ValueError(f"unexpected capture {path}")
    return data


def catalog():
    path = SCIENCE / "rules/gameplay.sqlite"
    verified(path, "c880adaedcfd6da7808302b3b76bb9cad7d3188b35ae78e780cff7b56e04477e")
    data = bytearray()
    with sqlite3.connect(f"file:{path}?immutable=1", uri=True) as db:
        for table, key, cost in (("Technologies", "Technology", True), ("Civics", "Civic", True),
                                 ("Governments", "Government", False), ("Policies", "Policy", False)):
            rows = db.execute(f"""SELECT Hash {', Cost' if cost else ''} FROM {table}
                JOIN Types ON Type = {key}Type ORDER BY {table}.rowid""").fetchall()
            data.extend(struct.pack("<I", len(rows)))
            for row in rows:
                data.extend(struct.pack("<ii" if cost else "<i", *row))
        tiers = [zlib.crc32(row[0].encode()) ^ 0xffffffff
                 for row in db.execute("SELECT * FROM GovernmentTiers ORDER BY rowid")]
        data.extend(struct.pack(f"<I{len(tiers)}I", len(tiers), *tiers))
    return data


def main(executable):
    techs = verified(SCIENCE / "action/before-game-techs.bin",
                     "620ac17f96188b1391156717a64fb993b47a087bc85ae09b277e516705cce367")
    culture = verified(CULTURE / "action/before-game-culture.bin",
                       "8e97cea7d41e371ab6970649d83ace696574f3c3d42c772e9d6346bcef23b5ee")
    records = []
    for label, tech_digest, culture_digest in CASES:
        name = f"action/{label}-player-0-0.bin"
        tech = verified(SCIENCE / name, tech_digest)
        civic = verified(CULTURE / name, culture_digest)
        # Empty front after completion shortens each record by one 32-bit key.
        shorter = 4 if label == "after" else 0
        records.append((tech[0x670d:0x6ca7 - shorter], civic[0x29c0:0x414f - shorter]))
    payload = catalog() + techs + culture + b"".join(a + b for a, b in records)
    result = subprocess.run([executable, "--archive"], input=payload, check=True,
                            stdout=subprocess.PIPE, timeout=300).stdout
    expected = [("game culture", culture)]
    for i in (0, 1, 1, 2, 3, 3):
        expected.extend(zip(("player technology", "player culture"), records[i]))
    for label, record in expected:
        if result[:len(record)] != record:
            pos = next((i for i, (a, b) in enumerate(zip(result, record)) if a != b), len(result))
            raise ValueError(f"{label} mismatch at byte {pos}")
        result = result[len(record):]
    if result:
        raise ValueError("trailing output")
    print(f"Matched {len(culture)} game culture bytes and {sum(len(a)+len(b) for a,b in records)} "
          "player bytes across eight records, plus both progress and both completion endpoints")


if __name__ == "__main__":
    main(sys.argv[1])
