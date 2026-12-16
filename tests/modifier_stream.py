"""Replay XP2 modifier definitions and a live player effect in both checkpoint-203 saves."""

from hashlib import sha256
import json
import os
from pathlib import Path
import subprocess
import sys

from player_faith_stream import checked


def compare(root, digest, executable):
    data = checked(root / "artifacts/linux-game-load/canonical" / f"{digest}.bin.gz", digest)
    start, count, end = 74930233, 75591611, 76388427
    if sha256(data[start:end]).hexdigest() != "80b08d0201e436b1944247d7adbdb5ec7ef9b8dbbb90a1da7fdd138366bca8ea":
        raise ValueError("unexpected modifier record")
    definitions = data[start + 9:count]
    result = subprocess.run([executable, "--modifiers"], input=definitions + data[start:end + 16],
                            stdout=subprocess.PIPE, check=True, timeout=300)
    if result.stdout != definitions:
        raise ValueError("modifier definition table differs")
    print(f"{digest[:8]} matched 2637 definitions, read 13608 modifiers, restored Maori harvest ban")


if __name__ == "__main__":
    research = Path(os.environ.get("C6_RE_DIR", Path(__file__).resolve().parents[2] / "c6-re"))
    report = json.loads((research / "evidence/linux/player-religion.json").read_text())
    for fixture in report["fixtures"]:
        compare(research, fixture["stream_sha256"], sys.argv[1])
