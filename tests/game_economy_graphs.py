"""Verify notifications, Congress and the consecutive Game records from Economy through pause in both XP2 saves."""

from hashlib import sha256
import json
import os
from pathlib import Path
import subprocess
import sys

from player_faith_stream import checked


def compare(root, fixture, name, executable, catalog):
    digest = fixture["stream_sha256"]
    data = checked(root / "linux-game-load/canonical" / f"{digest}.bin.gz", digest)
    trace = checked(root / "linux-save-normalization/checkpoint-203-owners" /
                    f"trace-{name}-1.jsonl.gz", fixture["trace_sha256"])
    owners = ["GameCore::Game::" + key for key in ("HeroesManager", "Economic::Manager", "Culture", "Techs")]
    ranges = []
    notices = []
    congress = []
    for line in trace.splitlines():
        if b'"owner":"GameCore::Congress::Manager"' in line:
            row = json.loads(line)
            if row["save"] == 1 and row["event"] == "owner":
                congress.append((row["start"], row["end"]))
        if b'"owner":"GameCore::Reporting::Notification::PlayerNotifications"' in line:
            row = json.loads(line)
            if row["save"] == 1 and row["event"] == "owner":
                notices.append((row["start"], row["end"]))
        if b'"owner":"GameCore::Game::' not in line:
            continue
        row = json.loads(line)
        if row["save"] == 1 and row["event"] == "owner" and row["owner"] in owners:
            ranges.append((row["owner"], row["start"], row["end"]))
    offsets = [73282907, 73282919, 73297131, 73312277, 73314260]
    if ranges != list(zip(owners, offsets, offsets[1:])):
        raise ValueError("unexpected manager boundaries")
    if congress != [(73203799, 73219919)]:
        raise ValueError("unexpected Congress manager boundaries")
    subprocess.run([executable, "--congress", catalog], input=data[73203799:73219919], check=True, timeout=300)
    print(f"{name} matched 16120 Congress bytes")
    end = offsets[-1] + 5
    if data[end:end + 17] != b"\x0c\0\0\0GAME_EFFECTS\x04":
        raise ValueError("unexpected GameEffects v4 boundary")
    chain = data[offsets[1]:end]
    if notices != [(76400879, 76404572)] + [(i, i + 16) for i in range(76404572, 76405580, 16)]:
        raise ValueError("unexpected PlayerNotifications boundaries")
    subprocess.run([executable, "--notifications"], input=data[76400871:76405580], check=True, timeout=300)
    print(f"{name} matched 4709 notification bytes including 12 entries")
    subprocess.run([executable, "--economy-graphs", catalog], input=chain, check=True, timeout=300)
    print(f"{name} matched {len(chain)} bytes through pause including 228 Great Works")


if __name__ == "__main__":
    research = Path(os.environ.get("C6_RE_DIR", Path(__file__).resolve().parents[2] / "c6-re"))
    catalog = research / "artifacts/linux-international-trade-completion/native-1/rules/gameplay.sqlite"
    if sha256(catalog.read_bytes()).hexdigest() != "c880adaedcfd6da7808302b3b76bb9cad7d3188b35ae78e780cff7b56e04477e":
        raise ValueError("unexpected gameplay catalog")
    report = json.loads((research / "evidence/linux/player-religion.json").read_text())
    for fixture, name in zip(report["fixtures"], ("benchmark", "captured"), strict=True):
        compare(research / "artifacts", fixture, name, sys.argv[1], catalog)
