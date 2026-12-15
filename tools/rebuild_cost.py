"""Summarize successful object compilations recorded in this checkout's Ninja log."""
import argparse
from collections import Counter
from datetime import datetime, timezone
from pathlib import Path
import re
import subprocess


ROOT = Path(__file__).resolve().parents[1]
BUILD = ROOT / "target/cpp"


def last_checkout():
    entry = subprocess.check_output(
        ["git", "reflog", "-1", "--grep-reflog=^checkout:", "--date=unix", "--format=%gD %H", "HEAD"],
        cwd=ROOT, text=True)
    match = re.search(r"@\{(\d+)\} ([0-9a-f]+)", entry)
    return (int(match[1]), match[2]) if match else (None, None)


def compilations(lines, since):
    for line in lines:
        fields = line.rstrip("\n").split("\t")
        if len(fields) != 5 or not fields[3].endswith(".o"):
            continue
        start, end, mtime, obj, _ = fields
        if int(mtime) >= since * 1_000_000_000:
            yield int(end) - int(start), obj


def group(obj):
    if obj.startswith(("CMakeFiles/c6.dir/", "CMakeFiles/c6_lua.dir/")):
        return "library"
    if obj.startswith("CMakeFiles/check_"):
        return "tests"
    return "other"


def fanout(lines, objects, headers):
    counts = Counter()
    selected = False
    for line in lines:
        if not line.startswith("    "):
            selected = line.partition(": #deps ")[0] in objects
        elif selected and line.strip() in headers:
            counts[line.strip()] += 1
    return counts


def touched_headers(objects, since):
    paths = subprocess.check_output(
        ["git", "ls-files", "-co", "--exclude-standard", "--", "*.hpp", "*.h"],
        cwd=ROOT, text=True).splitlines()
    headers = {str(ROOT / p) for p in paths
               if (ROOT / p).is_file() and (ROOT / p).stat().st_mtime >= since}
    if not headers:
        return Counter()
    with subprocess.Popen(["ninja", "-C", str(BUILD), "-t", "deps"],
                          stdout=subprocess.PIPE, text=True) as proc:
        counts = fanout(proc.stdout, objects, headers)
    if proc.returncode:
        raise SystemExit("Ninja dependency data unavailable")
    return counts


def changed_headers(checkout):
    if not checkout:
        return None
    changed = set()
    for args in (["diff", "--name-only", checkout], ["ls-files", "--others", "--exclude-standard"]):
        result = subprocess.run(["git", *args, "-z", "--", "*.hpp", "*.h"],
                                cwd=ROOT, text=True, capture_output=True)
        if result.returncode:
            return None
        changed.update(str(ROOT / p) for p in result.stdout.split("\0") if p)
    return changed


def leads(counts, changed):
    if changed is None:
        yield "touched", counts.most_common(3)
        return
    for differs, label in ((True, "differs from checkout or new"), (False, "touched, matches checkout")):
        group_counts = Counter({p: n for p, n in counts.items() if (p in changed) == differs})
        yield label, group_counts.most_common(2)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--since", type=int, help="Unix seconds (default: last Git checkout)")
    since = parser.parse_args().since
    checkout = None
    try:
        if since is None:
            since, checkout = last_checkout()
        if since is None:
            parser.error("no checkout found in HEAD reflog, pass --since")
        with (BUILD / ".ninja_log").open() as log:
            steps = list(compilations(log, since))
        objects = {obj for _, obj in steps}
        counts = Counter(group(obj) for _, obj in steps)
        print(f"Since {datetime.fromtimestamp(since, timezone.utc).isoformat()} | "
              f"{len(steps)} compiles (library {counts['library']}, tests {counts['tests']}, "
              f"other {counts['other']}) | {len(steps) - len(objects)} repeats | "
              f"{sum(ms for ms, _ in steps) / 1000:.1f}s summed elapsed")
        for ms, obj in sorted(steps, reverse=True)[:3]:
            print(f"  {ms / 1000:.1f}s  {obj.removeprefix('CMakeFiles/')}")
        if objects:
            headers = touched_headers(objects, since)
            for label, entries in leads(headers, changed_headers(checkout)):
                for path, count in entries:
                    print(f"  {count} compiled dependents  {Path(path).relative_to(ROOT)} ({label})")
    except (OSError, subprocess.CalledProcessError, ValueError, OverflowError) as error:
        parser.error(str(error))


if __name__ == "__main__":
    main()
