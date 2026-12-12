"""Exercise the capability queries against the archived Linux XP2 rules."""

from hashlib import sha256
import os
from pathlib import Path
import sqlite3
import subprocess
import sys


def main(executable):
    root = Path(os.environ.get("C6_RE_DIR", Path(__file__).resolve().parents[2] / "c6-re"))
    path = root / "artifacts/linux-small-trade-route/native-small-trade-route-2/rules/gameplay.sqlite"
    if sha256(path.read_bytes()).hexdigest() != "c880adaedcfd6da7808302b3b76bb9cad7d3188b35ae78e780cff7b56e04477e":
        raise ValueError("unexpected XP2 rules database")
    with sqlite3.connect(f"{path.resolve().as_uri()}?mode=ro&immutable=1", uri=True) as db:
        count, = db.execute("SELECT count(*) FROM GameCapabilities").fetchone()
        rows = db.execute("""SELECT t.Hash, t.Type FROM GameCapabilities AS g
                             JOIN Types AS t ON t.Type = g.GameCapability""").fetchall()
    inputs = [f"{count} {len(rows)}", *(f"{key & 0xffffffff} {name}" for key, name in rows)]
    subprocess.run([executable, "--archive"], input="\n".join(inputs), text=True, check=True, timeout=300)
    print(f"Checked {len(rows)} capability names and hashes from the Linux XP2 rules")


if __name__ == "__main__":
    main(sys.argv[1])
