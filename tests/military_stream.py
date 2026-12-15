"""Check v47 Control and Military owner ranges in checkpoint 203, captured save 1."""

import gzip
from hashlib import sha256
import os
from pathlib import Path
from struct import unpack_from
import subprocess
import sys


def compare(executable):
    root = Path(os.environ.get("C6_RE_DIR", Path(__file__).resolve().parents[2] / "c6-re"))
    digest = "85d858efc7f3bd405a3f2349c596d3cab8d36fbd04e8efbf1cdfe9cce40e87a8"
    catalog = root / "artifacts/linux-camp-pantheon/native-1/rules/gameplay.sqlite"
    if sha256(catalog.read_bytes()).hexdigest() != "c880adaedcfd6da7808302b3b76bb9cad7d3188b35ae78e780cff7b56e04477e":
        raise ValueError("unexpected XP2 catalog")
    save = gzip.decompress((root / f"artifacts/linux-game-load/canonical/{digest}.bin.gz").read_bytes())
    if sha256(save).hexdigest() != digest:
        raise ValueError("unexpected checkpoint 203 save")
    records = bytearray()
    for player, start, control, control_end, military, end in (
        (17, 51601776, 51700162, 51700308, 52172688, 52175570),
        (62, 66475503, 66994178, 66995860, 68631632, 68642346),
        (63, 69355892, 69454953, 69455659, 69828912, 69842964),
    ):
        for offset, version in ((start, 47), (control, 2), (military, 14)):
            if unpack_from("<II", save, offset) != (version, player):
                raise ValueError(f"unexpected player {player} record at {offset}")
        records.extend((save[control:control_end] + save[military:end]) * 2)
    restored = subprocess.check_output([executable, catalog], input=records)
    if restored != records:
        offset = next((i for i, (a, b) in enumerate(zip(restored, records)) if a != b), min(len(restored), len(records)))
        raise ValueError(f"military record differs at {offset}, wrote {len(restored)} of {len(records)} bytes")
    print(f"Players 17, 62 and 63 matched {len(records)} bytes in six Control and Military loads")


if __name__ == "__main__":
    compare(sys.argv[1])
