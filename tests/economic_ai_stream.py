"""Compare three v47 barbarian participant records using their original catalog."""
from hashlib import sha256
import os
from pathlib import Path
from struct import unpack_from
import subprocess
import sys


def components(path, digest, economy, research):
    body = path.read_bytes()
    if sha256(body).hexdigest() != digest:
        raise ValueError("unexpected barbarian player capture")
    strategic = economy + 1677
    tactical = research + 4134
    if (unpack_from("<2i", body) != (47, 63) or
            unpack_from("<2i", body, economy) != (4, 63) or
            unpack_from("<5i", body, economy + 104) != (3, 63, 0, -1, -1) or
            unpack_from("<iiBI", body, economy + 124) != (3, 63, 0, 8) or
            unpack_from("<4i", body, strategic) != (12, 63, 2, 63) or
            unpack_from("<4i", body, research) != (4, 63, -1, 116) or
            unpack_from("<4i", body, tactical - 20) != (1, 63, 3, 0) or
            unpack_from("<3i", body, tactical) != (2, 63, 131073)):
        raise ValueError("unexpected participant boundary")
    return body[economy:strategic] + body[research:tactical]


def samples(root):
    capture = root / "artifacts/linux-international-trade-completion/native-1"
    catalog = capture / "rules/gameplay.sqlite"
    if sha256(catalog.read_bytes()).hexdigest() != "c880adaedcfd6da7808302b3b76bb9cad7d3188b35ae78e780cff7b56e04477e":
        raise ValueError("unexpected gameplay catalog")
    before = components(capture / "action/before-player-63-0.bin",
                        "a50ab59277beaf9678863730c7836036d5388c75469988eef8b599a9c1407460", 127314, 132909)
    after = components(capture / "action/after-player-63-0.bin",
                       "727944294933b7ff37a9ec9d4db86d2e9b7319ac515368403d7293f480ca0343", 199802, 234117)
    return catalog, (before + after) * 2


def compare(executable):
    root = Path(os.environ.get("C6_RE_DIR", Path(__file__).resolve().parents[2] / "c6-re"))
    catalog, records = samples(root)
    restored = subprocess.check_output([executable, "--captured-economic-ai", catalog], input=records)
    if restored != records:
        offset = next((i for i, (a, b) in enumerate(zip(restored, records)) if a != b), min(len(restored), len(records)))
        raise ValueError(f"participant data differs at {offset}, wrote {len(restored)} of {len(records)} bytes")
    print(f"player 63 matched all {len(records)} bytes across four alternating loads")


if __name__ == "__main__":
    compare(sys.argv[1])
