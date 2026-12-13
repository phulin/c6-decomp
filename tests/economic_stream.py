"""Compare the inactive GameEconomic record in four archived Linux XP2 core streams."""

from hashlib import sha256
import os
from pathlib import Path
import subprocess
import sys

ROOT = Path(os.environ.get("C6_RE_DIR", Path(__file__).resolve().parents[2] / "c6-re"))
GRANARY = ROOT / "artifacts/linux-granary-growth/native-1/action"
RESEARCH = ROOT / "artifacts/linux-research-batch/frozen-6321bbe/source/artifacts/native-research-batch-1/action"
CAPTURES = [
    (GRANARY / "before-core.bin", 1276354, "8bbde07b521292d022de422a2c3466defc4943bb7439204f7453ff834f665fce"),
    (GRANARY / "after-core.bin", 1375816, "a453260fd28dff9ac66b588503e8ab431978e96947143de8394acdcd209c3e7f"),
    (RESEARCH / "before-core.bin", 1159617, "86099d3519a30065882867cbe0ae8920311dc24bad97649d4c2d3e2c3c0e9fca"),
    (RESEARCH / "completion-before-core.bin", 1159617, "74967c33dc1f37da10010b1f6e36f25a1e2839e80990a9abd42e1579d40f5adc"),
]


def compare(executable):
    size = 4 + 4 + 64 * (4 + 52 * 4) + 4 + 52 * 12 + 4 + 4
    for path, offset, digest in CAPTURES:
        data = path.read_bytes()
        if sha256(data).hexdigest() != digest:
            raise ValueError(f"unexpected capture {path}")
        body = data[offset:offset + size]
        encoded = subprocess.check_output([executable, "--captured"], input=body)
        if encoded != body:
            raise ValueError(f"economic record differs at {path} + {offset}")


if __name__ == "__main__":
    compare(sys.argv[1])
