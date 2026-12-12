"""Compare sequential hotseat scheduling against archived Linux XP2 observations."""

from hashlib import sha256
import json
import os
from pathlib import Path
import subprocess
import sys

ROOT = Path(os.environ.get("C6_RE_DIR", Path(__file__).resolve().parents[2] / "c6-re"))
CAPTURE = ROOT / "artifacts/linux-plantation-luxury/native-1"
FIELDS = (
    "pass", "turn", "phase", "local", "pending", "needs_update", "advance", "ai",
    "processing", "new_turn", "observed_owner", "human", "active", "activation_complete",
    "player_decision_ready", "queued_owner", "npc_updates",
)


def verify(data, digest):
    actual = sha256(data).hexdigest()
    if actual != digest:
        raise ValueError(f"expected SHA-256 {digest}, got {actual}")


def queued_requests():
    data = (CAPTURE / "startup/events.jsonl").read_bytes()
    verify(data, "97276ef3b75e76e85e540efbbee41e54b33cf6b389f34c255fe6c2a18b64b27a")
    owner = None
    count = 0
    for line in data.splitlines():
        event = json.loads(line)
        kind = event["kind"]
        if kind == "external_end_turn_queued":
            if owner is not None or event["inline_message_execution"]:
                raise ValueError("unexpected NPC queue sequence")
            owner = event["owner"]
            count = 1
        elif kind == "external_end_turn_pending_return" and owner is not None:
            if owner != event["owner"]:
                raise ValueError("NPC owner changed before completion")
            count += 1
        elif kind == "external_end_turn_original_execute":
            if owner != event["owner"]:
                raise ValueError("executed a different NPC completion")
            yield owner, count
            owner = None
    if owner is not None:
        raise ValueError("unprocessed NPC completion")


def observations():
    files = [
        CAPTURE / f"action/round-{turn}-owner{owner}/turn-readiness.jsonl"
        for turn in range(1, 7) for owner in (0, 1)
    ]
    captures = [path.read_bytes() for path in files]
    verify(b"".join(captures), "c50d226ae896cfd6f8d0e49902d56e8383014d6b13b982fe395e8ec9da0a1b5a")
    queue = queued_requests()
    for path, data in zip(files, captures, strict=True):
        records = [json.loads(line) for line in data.splitlines()]
        for index, (status, boundary) in enumerate(zip(records[::2], records[1::2], strict=True)):
            if (status["pass"] != index or boundary["pass"] != index
                    or boundary["requires_legal_unit_action"]):
                raise ValueError(f"unexpected observation at {path}, pass {index}")
            status["player_decision_ready"] = boundary["player_decision_ready"]
            request = next(queue) if status["pending"] else (-1, 0)
            status["queued_owner"], status["npc_updates"] = request
            yield path.parent.name, tuple(int(status[key]) for key in FIELDS)
    if next(queue, None) is not None:
        raise ValueError("more NPC requests than pending observations")


def compare(executable):
    result = subprocess.run([executable, "--trace"], timeout=300, check=True, text=True,
                            stdout=subprocess.PIPE)
    rows = result.stdout.splitlines()
    for (name, native), line in zip(observations(), rows, strict=True):
        cpp = tuple(map(int, line.split()))
        for key, expected, actual in zip(FIELDS, native, cpp, strict=True):
            if actual != expected:
                raise ValueError(f"{name}, pass {native[0]}, {key}: native {expected}, C++ {actual}")
    print(f"Matched {len(rows)} turn boundaries across 6 rounds with externally supplied NPC decisions")


if __name__ == "__main__":
    compare(sys.argv[1])
