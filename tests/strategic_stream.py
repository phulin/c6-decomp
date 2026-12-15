"""Check the archived v47 barbarian strategic state through the live C++ receiver."""

from hashlib import sha256
import os
from pathlib import Path
from struct import unpack_from
import subprocess
import sys


def component(path, digest, start, end):
    body = path.read_bytes()
    if sha256(body).hexdigest() != digest:
        raise ValueError("unexpected barbarian capture")
    # CityPlanner v2 follows the v12 player header. Homeland v1 is the next component.
    if (unpack_from("<2I", body) != (47, 63) or
            unpack_from("<4I", body, start) != (12, 63, 2, 63) or
            unpack_from("<4i", body, end) != (1, 63, 65536, -1)):
        raise ValueError("unexpected participant boundary")
    return body[start:end]


def compare(executable):
    root = Path(os.environ.get("C6_RE_DIR", Path(__file__).resolve().parents[2] / "c6-re"))
    capture = root / "artifacts/linux-international-trade-completion/native-1"
    catalog = capture / "rules/gameplay.sqlite"
    if sha256(catalog.read_bytes()).hexdigest() != "c880adaedcfd6da7808302b3b76bb9cad7d3188b35ae78e780cff7b56e04477e":
        raise ValueError("unexpected gameplay catalog")
    before = component(capture / "action/before-player-63-0.bin",
                       "a50ab59277beaf9678863730c7836036d5388c75469988eef8b599a9c1407460", 128991, 130535)
    after = component(capture / "action/after-player-63-0.bin",
                      "727944294933b7ff37a9ec9d4db86d2e9b7319ac515368403d7293f480ca0343", 201479, 231743)
    records = (before + after) * 2
    restored = subprocess.check_output([executable, "--captured-strategy", catalog], input=records)
    if restored != records:
        offset = next((i for i, (a, b) in enumerate(zip(restored, records)) if a != b), min(len(restored), len(records)))
        raise ValueError(f"strategic record differs at {offset}, wrote {len(restored)} of {len(records)} bytes")
    print(f"player 63 matched all {len(records)} bytes across four alternating loads")


if __name__ == "__main__":
    compare(sys.argv[1])
