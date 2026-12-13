"""Compare city keys with the pinned Linux XP2 second-city player streams."""

from hashlib import sha256
import os
from pathlib import Path
import re
import struct
import subprocess
import sys

ROOT = Path(os.environ.get("C6_RE_DIR", Path(__file__).resolve().parents[2] / "c6-re"))
CAPTURE = ROOT / "artifacts/linux-second-city/native-1"


def verified(path, digest):
    data = (CAPTURE / path).read_bytes()
    if sha256(data).hexdigest() != digest:
        raise ValueError(f"unexpected XP2 second-city file {path}")
    return data


def main(executable):
    catalog = "rules/gameplay.sqlite"
    random = "action/before-random.bin"
    verified(catalog, "c880adaedcfd6da7808302b3b76bb9cad7d3188b35ae78e780cff7b56e04477e")
    state = verified(random, "333faaa531dd3649279750cb8625978b0fa67b68515ce40e904214640b53dde1")
    before = verified("action/before-player-0-0.bin", "bb57fcb392ee6201cfc155dfdaad3a3106e66ed13be2c164b4da4f6dc75579f7")
    after = verified("action/after-player-0-0.bin", "d97cbfb98bd6d2a9439c021194e2cafda4d59ade29e558cb0908de1817fe5eb4")
    pattern = rb"LOC_CITY_NAME_[A-Z_]+"
    capital, = re.findall(pattern, before)
    keys = re.findall(pattern, after)
    if len(keys) != 2 or keys[0] != capital:
        raise ValueError("unexpected city list in player streams")
    output = subprocess.check_output([executable, CAPTURE / catalog, CAPTURE / random], timeout=300)
    first, second, end = output.splitlines()
    if [first, second] != keys:
        raise ValueError(f"expected {keys}, got {[first, second]}")
    # Only the pre-operation and end-of-round states were recorded.
    seed, calls = struct.unpack_from("<II", state, 4)
    expected_seed = (seed * 0x41C64E6D + 12345) & 0xFFFFFFFF
    if list(map(int, end.split())) != [calls + 1, expected_seed]:
        raise ValueError("unexpected RNG state after naming")
    print(f"Matched both archived city names assuming gameplay draw {calls + 1} for the second city")


if __name__ == "__main__":
    main(sys.argv[1])
