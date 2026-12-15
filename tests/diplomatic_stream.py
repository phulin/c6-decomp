"""Compare v18 Diplomatic records with unchanged checkpoint 203 bytes."""
import gzip
from hashlib import sha256
import os
from pathlib import Path
from struct import unpack_from
import subprocess
import sys


def compare(executable):
    root = Path(os.environ.get("C6_RE_DIR", Path(__file__).resolve().parents[2] / "c6-re"))
    catalog = root / "artifacts/linux-international-trade-completion/native-1/rules/gameplay.sqlite"
    if sha256(catalog.read_bytes()).hexdigest() != "c880adaedcfd6da7808302b3b76bb9cad7d3188b35ae78e780cff7b56e04477e":
        raise ValueError("unexpected gameplay catalog")
    digest = "85d858efc7f3bd405a3f2349c596d3cab8d36fbd04e8efbf1cdfe9cce40e87a8"
    archive = gzip.decompress((root / f"artifacts/linux-game-load/canonical/{digest}.bin.gz").read_bytes())
    if sha256(archive).hexdigest() != digest:
        raise ValueError("unexpected captured save")
    records = bytearray()
    # Captured owner trace, save 1. Economic v4 follows each record.
    for player, start, end in [(17, 51801866, 51887789), (63, 69478353, 69542660), (0, 6191673, 6295227)]:
        if unpack_from("<II", archive, start) != (18, player) or unpack_from("<II", archive, end) != (4, player):
            raise ValueError(f"unexpected player {player} component boundary")
        records.extend(archive[start:end])
    records *= 2
    restored = subprocess.check_output([executable, catalog], input=records)
    if restored != records:
        at = next((i for i, (a, b) in enumerate(zip(restored, records)) if a != b), min(len(records), len(restored)))
        raise ValueError(f"diplomatic record differs at {at}, wrote {len(restored)} of {len(records)} bytes")
    print(f"players 17, 63 and 0 matched all {len(records)} bytes across two loads")


if __name__ == "__main__":
    compare(sys.argv[1])
