"""Compare the archived barbarian Control, InfluenceMap, Planning and BehaviorTree manager records."""
from hashlib import sha256
import os
from pathlib import Path
from struct import unpack_from
import subprocess
import sys


def components(path, digest, control, manager):
    body = path.read_bytes()
    if sha256(body).hexdigest() != digest:
        raise ValueError("unexpected barbarian player capture")
    if (unpack_from("<2I", body) != (47, 63) or
            unpack_from("<5i", body, control) != (2, 63, -1, 65537, 16) or
            unpack_from("<7I", body, control + 130) != (2, 0, 0, 1, 63, 2, 63) or
            unpack_from("<4I", body, manager) != (1, 63, 3, 1) or
            unpack_from("<9I", body, manager + 238) != (65537, 16, 8, 1, 0, 5, 6, 63, 196610) or
            unpack_from("<3i", body, manager + 1044) != (2, -1, -1)):
        raise ValueError("unexpected component boundary")
    return body[control:control + 150] + body[manager:manager + 1044]


def compare(executable):
    root = Path(os.environ.get("C6_RE_DIR", Path(__file__).resolve().parents[2] / "c6-re"))
    capture = root / "artifacts/linux-camp-pantheon/native-1"
    catalog = capture / "rules/gameplay.sqlite"
    if sha256(catalog.read_bytes()).hexdigest() != "c880adaedcfd6da7808302b3b76bb9cad7d3188b35ae78e780cff7b56e04477e":
        raise ValueError("unexpected gameplay catalog")
    before = components(capture / "action/before-player-63-0.bin",
                        "51fe7e2d51cb8375d97a3bf814cd668cb336e31139f7695ea3c691014bf43472", 59089, 151646)
    after = components(capture / "action/after-player-63-0.bin",
                       "6c6dc8214e2b841e1373e139453bb3b8f2f5637a8a2a567b813dfbc7c68f7cbe", 58965, 151558)
    records = (before + after) * 2
    restored = subprocess.check_output([executable, "--captured-tree", catalog], input=records)
    if restored != records:
        offset = next((i for i, (a, b) in enumerate(zip(restored, records)) if a != b), min(len(restored), len(records)))
        raise ValueError(f"tree record differs at {offset}, wrote {len(restored)} of {len(records)} bytes")
    print(f"player 63 matched all {len(records)} bytes across four loads")


if __name__ == "__main__":
    compare(sys.argv[1])
