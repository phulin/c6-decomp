"""Replay hash-pinned Linux XP2 damage observations against the standalone CLI."""

from hashlib import sha256
import json
import os
from pathlib import Path
import subprocess
import sys

ROOT = Path(os.environ.get("C6_RE_DIR", Path(__file__).resolve().parents[2] / "c6-re"))
GARRISON = 0x5E97D629


def verify(data, digest):
    actual = sha256(data).hexdigest()
    if actual != digest:
        raise ValueError(f"expected SHA-256 {digest}, got {actual}")
    return data.decode("ascii").splitlines()


def compare(executable, requests, expected):
    result = subprocess.run([executable, "combat"], timeout=300, check=True, text=True,
                            input="".join(row + "\n" for row in requests), stdout=subprocess.PIPE)
    for index, (request, native, cpp) in enumerate(
            zip(requests, expected, result.stdout.splitlines(), strict=True)):
        if native != cpp:
            raise ValueError(f"case {index}, input {request!r}, native {native!r}, C++ {cpp!r}")
    print(f"Matched {len(requests)} damage results")


def average(executable):
    base = ROOT / "artifacts/linux-combat-kernel"
    inputs = verify((base / "synthetic-input.txt").read_bytes(),
                    "bf9c310ba7c2f430cd26c8ba4db6e84efeb24f4c75e9f9cb137aa1c4a46a680a")
    capture = verify((base / "native-3/damage.txt").read_bytes(),
                     "12c042d7bace3cd4f5ebcd566e62e8bd5b9b831c6c01e86d602833df4d4bcecd")
    expected = []
    for index, row in enumerate(capture[4:-1]):
        sequence, damage = row.split()
        if int(sequence) != index:
            raise ValueError(f"missing average damage case {index}")
        expected.append(damage)
    compare(executable, inputs, expected)


def randomized(executable):
    base = [5120, 5120, 100, 0, 100, 4294967295, 10, 1, 24, 0, 0, 0]
    changes = [
        {}, {0: 0}, {1: 0}, {0: 0, 1: 0}, {2: 0}, {7: 101},
        {5: GARRISON}, {5: GARRISON, 3: 99}, {5: GARRISON, 3: 100},
        {5: GARRISON, 11: 1}, {5: GARRISON, 4: 0}, {5: GARRISON, 4: -1},
        {8: 2147483647}, {8: -2147483648}, {0: -2147483648, 1: 2147483647},
        {0: -1, 1: 1},
    ] + [{}] * 64
    rows = [" ".join(str(change.get(i, v)) for i, v in enumerate(base)) for change in changes]
    verify(("\n".join(rows) + "\n").encode("ascii"),
           "c3c3790be34195abaa4da9da402746083d0554fe5c3869b9cd354a7f36f2059d")
    path = ROOT / "artifacts/linux-combat-random/native-1/observations.txt"
    capture = verify(path.read_bytes(),
                     "fbb8256d9a0903994a0291f95cfb4785cb9eb24c06f4d97fec645e8471122a11")
    profile, initial, *cases = [json.loads(line) for line in capture if line.startswith("{")]
    if profile["global_extra_damage"] != 12:
        raise ValueError("unexpected randomized damage profile")

    def stream(state):
        return f"{state['seed']} {state['calls']}"

    before = stream(initial["state"])
    requests, expected = [], []
    for index, (case, row) in enumerate(zip(cases, rows, strict=True)):
        if case["index"] != index or before != stream(case["before"]):
            raise ValueError(f"broken native sequence at case {index}")
        requests.append(f"{row} {before}")
        before = stream(case["after"])
        expected.append(f"{case['damage']} {before}")
    compare(executable, requests, expected)


if __name__ == "__main__":
    average(sys.argv[1])
    randomized(sys.argv[1])
