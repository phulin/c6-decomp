"""Keep games recorded from the original, and replay them on the compiled C++.

  save NAME LOG RULES TURNS SEED   keep a recorded game. LOG is the file from
                                   audit.so, with LOG.config and LOG.setup next
                                   to it. RULES has the two databases.
  check [NAME...]                  replay games at once, longest first, and stop
                                   each at its first different line

Games stay in target/games. They come from the original, so do not commit them.
"""
import argparse
from concurrent.futures import as_completed, ThreadPoolExecutor
import gzip
import hashlib
from itertools import zip_longest
import json
import os
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile
import time

ROOT = Path(__file__).resolve().parents[2]
GAMES = ROOT / "target/games"
BINARY = ROOT / "target/cpp-profile/harness/c6"
DATABASES = ("gameplay.sqlite", "configuration.sqlite")


def save(args):
    folder = GAMES / args.name
    if folder.exists():
        raise SystemExit(f"{folder} exists")
    policies = "random"
    for line in Path(f"{args.log}.config").read_text().splitlines():
        words = line.split()
        if words and words[0] == "policies":
            policies = words[1]
    digest = hashlib.sha256(b"".join((args.rules / name).read_bytes() for name in DATABASES)).hexdigest()[:16]
    rules = GAMES / "rules" / digest
    if not rules.exists():
        rules.mkdir(parents=True)
        for name in DATABASES:
            shutil.copyfile(args.rules / name, rules / name)
    folder.mkdir()
    shutil.copyfile(f"{args.log}.setup", folder / "settings")
    lines = 0
    with open(args.log, "rb") as log, gzip.open(folder / "trace.gz", "wb", 1) as trace:
        for line in log:
            if not line.startswith(b"started"):
                line = line.rstrip()
                trace.write(line + b"\n")
                lines += 1
    game = {"turns": args.turns, "seed": args.seed, "policies": policies, "rules": digest, "lines": lines}
    if line != b"finished":
        game["cut"] = True  # The recording stopped early. Compare as far as it goes.
    (folder / "game.json").write_text(json.dumps(game, indent=1) + "\n")


def replay(name, binary):
    """Returns whether the game was the same, and a line that says so."""
    folder = GAMES / name
    game = json.loads((folder / "game.json").read_text())
    rules = GAMES / "rules" / game["rules"]
    start = time.monotonic()
    with tempfile.TemporaryDirectory() as temporary:
        pipe = Path(temporary) / "trace"
        os.mkfifo(pipe)
        with open(Path(temporary) / "errors", "w+b") as errors:
            process = subprocess.Popen(
                [binary, rules / DATABASES[0], rules / DATABASES[1], folder / "settings", pipe, str(game["turns"]),
                 str(game["seed"]), game["policies"]], stdout=errors, stderr=errors)
            # Hold the pipe open, so that a program that never opens it does not block the reader.
            holder = os.open(pipe, os.O_RDWR)
            count, turn, different = 0, b"", None
            with open(pipe, "rb") as ours, gzip.open(folder / "trace.gz", "rb") as original:
                for wanted, line in zip_longest(original, read(ours, process, lambda: os.close(holder))):
                    if wanted is None and game.get("cut"):
                        break
                    count += 1
                    if (line or b"").rstrip() != (wanted or b"").rstrip():
                        different = wanted, line
                        break
                    if line.startswith(b"turn"):
                        turn = line.split()[1]
            if different or game.get("cut"):
                process.kill()
            status = process.wait()
            errors.seek(0)
            missing = [text for text in errors.read().decode(errors="replace").splitlines() if "missing function" in text]
    seconds = time.monotonic() - start
    if not different:
        return True, f"same       {name}: {count} lines, {seconds:.0f}s"
    wanted, line = ((text or b"(end)").decode(errors="replace").strip()[:200] for text in different)
    crash = "" if status == -9 else f"\n  exit {status}"
    return False, (f"DIFFERENT  {name}: line {count}, turn {turn.decode() or 'none'}, {seconds:.0f}s\n  original {wanted}\n"
                   f"  ours     {line}{crash}" + "".join(f"\n  {text}" for text in missing[:1]))


def read(pipe, process, release):
    """Lines of the trace. Lets go of our own hold on the pipe once the program has it open."""
    while True:
        opened = any(os.path.realpath(link) == os.path.realpath(pipe.name)
                     for link in Path(f"/proc/{process.pid}/fd").glob("*")) if process.poll() is None else False
        if opened or process.poll() is not None:
            break
        time.sleep(0.01)
    release()
    yield from pipe


def check(args):
    names = args.names or sorted(path.parent.name for path in GAMES.glob("*/game.json"))
    if not names:
        raise SystemExit(f"no games in {GAMES}")
    # The longest first, so that none is left to run alone at the end.
    names.sort(key=lambda name: -json.loads((GAMES / name / "game.json").read_text())["lines"])
    start, failed = time.monotonic(), 0
    # A copy, so that a rebuild cannot change it under a game.
    with tempfile.TemporaryDirectory() as temporary:
        binary = shutil.copy(args.binary, temporary)
        with ThreadPoolExecutor(args.jobs) as pool:
            for future in as_completed([pool.submit(replay, name, binary) for name in names]):
                same, text = future.result()
                failed += not same
                if not same or args.verbose:
                    print(text, flush=True)
    print(f"{len(names) - failed} of {len(names)} games same, {time.monotonic() - start:.0f}s")
    return failed > 0


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    commands = parser.add_subparsers(required=True)
    command = commands.add_parser("save")
    command.add_argument("name")
    command.add_argument("log", type=Path)
    command.add_argument("rules", type=Path)
    command.add_argument("turns", type=int)
    command.add_argument("seed", type=int)
    command.set_defaults(run=save)
    command = commands.add_parser("check")
    command.add_argument("names", nargs="*")
    command.add_argument("--binary", type=Path, default=BINARY)
    command.add_argument("-j", "--jobs", type=int, default=max(1, (os.cpu_count() or 2) - 3))
    command.add_argument("-v", "--verbose", action="store_true", help="also list the games that are the same")
    command.set_defaults(run=check)
    args = parser.parse_args()
    sys.exit(args.run(args))


if __name__ == "__main__":
    main()
