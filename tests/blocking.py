"""Compare automatic activation and cleanup with the two archived native scans."""

from hashlib import sha256
import json
import os
from pathlib import Path
import subprocess
import sys

ROOT = Path(os.environ.get("C6_RE_DIR", Path(__file__).resolve().parents[2] / "c6-re"))
capture = ROOT / "artifacts/linux-notification-lifecycle/native-passive-1/observations.jsonl"
data = capture.read_bytes()
if sha256(data).hexdigest() != "aa81095ebdea3c091cb910e8335d68d6277a4f047445329020de4192c572c9d6":
    raise ValueError("unexpected native notification capture")
events = [json.loads(line) for line in data.splitlines()]


def stage(name):
    return [event for event in events if event["stage"] == name]


def identity(record):
    return int(record["identity_bits"], 16)


def state(record):
    return (identity(record), int(record["type_hash"], 16), record["severity"],
            record["default_blocking"], record["lock_count"], int(record["dismissed"]),
            int(record["native_auto_activate"]), int(record["activated"]))


def row(*values):
    return " ".join(map(str, values))


first, second = stage("find_entry")
start = first["list"]
end = stage("update_return")[0]["manager"]["selected"]
network = first["network_multiplayer"]
icons = {e["instance"]: e["show_icon_single_player"] for e in stage("icon")}
overrides = {e["instance"]["handle"]: e["effective_native_severity_override"] for e in stage("severity")}
initial = [row(start["owner"], start["next_id"], int(network), first["threshold"])]
for record in start["records"]:
    key = record["handle"]
    if record["pool_order"] or record["slots"]["activate"] != "0x2d2dd80":
        raise ValueError("expected empty pools and base activation")
    # The activated short circuit omits the icon query. Overrides are
    # observed only if IsAutoActivate returns true.
    forced = not record["activated"] and not network and not icons[key]
    override = overrides[key] if record["activated"] or forced or record["native_auto_activate"] else False
    initial.append(row(*state(record), int(forced), int(override), record["pool"]))

expected = []
checks = iter(stage("auto_exit"))
for scan, selection in zip((first, second), stage("selected_return"), strict=True):
    for record in scan["list"]["records"]:
        check = next(checks)
        if check["instance"] != record["handle"]:
            raise ValueError("out of order eligibility checks")
        expected.append(row("read", *state(record), int(check["is_auto_activate"])))
    selected = selection["selected"]
    expected.append(row("selected", identity(selected) if selected else 0))
    if selected:
        activation, = stage("activate_call")
        expected.append(row("activate", identity(activation["selected"]), activation["activation_argument"]))
expected.append(row("next", end["next_id"]))
expected.extend(row("live", *state(record)) for record in end["records"])
for release in stage("release_call"):
    record = release["released"]
    expected.append(row("pool", record["pool"], *state(record), 0))

actual = subprocess.run([sys.argv[1], "--captured"], input="\n".join(initial) + "\n", text=True,
                        check=True, stdout=subprocess.PIPE).stdout.splitlines()
for index, (result, reference) in enumerate(zip(actual, expected, strict=True)):
    if result != reference:
        raise ValueError(f"row {index} expected {reference}, got {result}")
print(f"Matched {len(actual)} native notification rows from two scans, activation and cleanup")
