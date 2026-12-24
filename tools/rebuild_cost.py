"""Summarize successful object compilations recorded in this checkout's Ninja log."""
import argparse
from collections import Counter
from datetime import datetime, timezone
import os
from pathlib import Path
import re
import shutil
import stat
import subprocess
import tempfile


ROOT = Path(__file__).resolve().parents[1]
BUILD = ROOT / "target/cpp"


def checkout_context():
    """Return the latest checkout time, its new commit, and the old HEAD commit."""
    try:
        result = subprocess.run(
            ["git", "reflog", "--date=unix", "--format=%gD%x00%H%x00%gs", "HEAD"],
            cwd=ROOT, text=True, capture_output=True)
    except OSError:
        return None, None, None
    if result.returncode:
        return None, None, None

    records = []
    for line in result.stdout.splitlines():
        fields = line.split("\0", 2)
        if len(fields) != 3:
            continue
        selector, commit, subject = fields
        match = re.search(r"@\{(\d+)\}", selector)
        records.append((int(match[1]) if match else None, commit, subject))
    for index, (since, commit, subject) in enumerate(records):
        if since is not None and subject.startswith("checkout:"):
            previous = records[index + 1][1] if index + 1 < len(records) else None
            return since, commit, previous
    return None, None, None


def compilation_records(lines, since):
    for line in lines:
        fields = line.rstrip("\n").split("\t")
        if len(fields) != 5 or not fields[3].endswith(".o"):
            continue
        start, end, mtime, obj, _ = fields
        if int(mtime) >= since * 1_000_000_000:
            yield int(end) - int(start), obj, int(mtime)


def compilations(lines, since):
    for duration_ms, obj, _ in compilation_records(lines, since):
        yield duration_ms, obj


def last_compile_windows(lines, since):
    """Return approximate windows for each object's latest selected compile."""
    latest = {}
    for duration_ms, obj, mtime_ns in compilation_records(lines, since):
        if obj not in latest or mtime_ns >= latest[obj][0]:
            latest[obj] = (mtime_ns,
                           (mtime_ns - duration_ms * 1_000_000, mtime_ns))
    return {obj: window for obj, (_, window) in latest.items()}


def group(obj):
    if obj.startswith(("reconstruction/tests/", "reconstruction/test_support/")):
        return "tests"
    if obj.startswith("reconstruction/"):
        return "library"
    if obj.startswith(("CMakeFiles/c6.dir/", "CMakeFiles/c6_lua.dir/")):
        return "library"
    if obj.startswith("CMakeFiles/check_"):
        return "tests"
    return "other"


def repo_path(path):
    """Convert a Ninja path to a Git-relative path, resolving relatives from BUILD."""
    root = os.path.normpath(os.path.abspath(ROOT))
    candidate = path if os.path.isabs(path) else os.path.join(BUILD, path)
    candidate = os.path.normpath(os.path.abspath(candidate))
    try:
        if os.path.commonpath((root, candidate)) != root:
            return None
    except ValueError:
        return None
    return os.path.relpath(candidate, root).replace(os.sep, "/")


def dependency_data(lines, objects, headers):
    """Read selected source/header dependencies and touched-header fanout together."""
    dependencies = {}
    fanout = Counter()
    selected = None
    for line in lines:
        if not line.startswith("    "):
            obj = line.partition(": #deps ")[0]
            selected = obj if obj in objects else None
            if selected is not None:
                dependencies.setdefault(selected, set())
        elif selected is not None:
            path = repo_path(line.strip())
            if path is None or path in dependencies[selected]:
                continue
            dependencies[selected].add(path)
            if path in headers:
                fanout[path] += 1
    return dependencies, fanout


def dependency_fanout(objects, headers, log_dir=None):
    # Even -t deps can replace Ninja's logs during compaction, leaving a
    # running build writing to an unlinked file. Only expose a private copy.
    with tempfile.TemporaryDirectory() as directory:
        snapshot = Path(directory)
        try:
            shutil.copyfile((log_dir or BUILD) / ".ninja_deps", snapshot / ".ninja_deps")
        except FileNotFoundError:
            return {}, Counter()
        # Ninja lists records only for outputs with a deps binding. Resolve
        # relative paths against BUILD as usual, ignoring snapshot mtimes.
        with (snapshot / "build.ninja").open("w") as manifest:
            for obj in objects:
                path = obj.replace("$", "$$").replace(" ", "$ ").replace(":", "$:")
                manifest.write(f"build {path}: phony\n  deps = gcc\n")
        with subprocess.Popen(["ninja", "-n", "-t", "deps"], cwd=snapshot,
                              stdout=subprocess.PIPE, text=True) as proc:
            result = dependency_data(proc.stdout, objects, headers)
    if proc.returncode:
        raise SystemExit("Ninja dependency data unavailable")
    return result


def tracked_source_headers():
    """List tracked project source/header files; generated build files are excluded."""
    patterns = ("*.c", "*.cc", "*.cpp", "*.cxx", "*.h", "*.hh", "*.hpp",
                "*.hxx", "*.inc", "*.inl", "*.ipp", "*.tpp")
    return set(subprocess.check_output(
        ["git", "ls-files", "-z", "--", *patterns], cwd=ROOT,
        text=True).split("\0")) - {""}


def potential_stale_objects(lines, since, dependencies, tracked_paths, file_mtimes=None):
    """Find tracked dependencies touched during each object's latest compile window."""
    windows = last_compile_windows(lines, since)
    candidates = set().union(*(dependencies.get(obj, set()) for obj in windows))
    candidates &= tracked_paths
    mtimes = {} if file_mtimes is None else file_mtimes
    for path in candidates:
        if path in mtimes:
            continue
        try:
            info = (ROOT / path).stat()
        except OSError:
            mtimes[path] = None
            continue
        mtimes[path] = info.st_mtime_ns if stat.S_ISREG(info.st_mode) else None

    matches = []
    for obj, (start_ns, end_ns) in windows.items():
        for path in dependencies.get(obj, set()):
            if path not in tracked_paths:
                continue
            mtime_ns = mtimes.get(path)
            if mtime_ns is not None and start_ns < mtime_ns < end_ns:
                matches.append((obj, path, mtime_ns, start_ns, end_ns))
    return matches


def touched_headers(since, file_mtimes=None):
    paths = subprocess.check_output(
        ["git", "ls-files", "-co", "--exclude-standard", "--", "*.hpp", "*.h", "*.inl"],
        cwd=ROOT, text=True).splitlines()
    touched = set()
    for path in paths:
        try:
            info = (ROOT / path).stat()
        except OSError:
            if file_mtimes is not None:
                file_mtimes[path] = None
            continue
        mtime_ns = info.st_mtime_ns if stat.S_ISREG(info.st_mode) else None
        if file_mtimes is not None:
            file_mtimes[path] = mtime_ns
        if mtime_ns is not None and info.st_mtime >= since:
            touched.add(path)
    return touched


def changed_headers(checkout):
    if not checkout:
        return None
    changed = set()
    for args in (("diff", "--name-only", checkout),
                 ("ls-files", "--others", "--exclude-standard")):
        result = subprocess.run(["git", *args, "-z", "--", "*.hpp", "*.h", "*.inl"],
                                cwd=ROOT, text=True, capture_output=True)
        if result.returncode:
            return None
        changed.update(path for path in result.stdout.split("\0") if path)
    return changed


def git_paths(*args):
    result = subprocess.run(["git", *args, "-z", "--"], cwd=ROOT,
                            text=True, capture_output=True)
    if result.returncode:
        return None
    return {path for path in result.stdout.split("\0") if path}


def changed_paths(checkout, previous):
    """Return paths changed by the checkout transition and current worker edits."""
    if not checkout or not previous:
        return None
    inherited = git_paths("diff", "--name-only", "--no-renames", previous, checkout)
    tracked_worker = git_paths("diff", "--name-only", "--no-renames", checkout)
    untracked_worker = git_paths("ls-files", "--others", "--exclude-standard")
    if any(paths is None for paths in (inherited, tracked_worker, untracked_worker)):
        return None
    return inherited, tracked_worker | untracked_worker


def overlap_counts(objects, dependencies, inherited, worker):
    """Count distinct selected objects by which changed-path sets they depend on."""
    counts = Counter({"inherited only": 0, "worker only": 0, "both": 0, "neither": 0})
    for obj in objects:
        paths = dependencies.get(obj, set())
        inherited_hit = bool(paths & inherited)
        worker_hit = bool(paths & worker)
        if inherited_hit and worker_hit:
            counts["both"] += 1
        elif inherited_hit:
            counts["inherited only"] += 1
        elif worker_hit:
            counts["worker only"] += 1
        else:
            counts["neither"] += 1
    return counts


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
    parser.add_argument("--native", action="store_true", help="read the Clang 6 XP2 archive build log")
    args = parser.parse_args()
    requested_since = args.since
    log_dir = BUILD / "reconstruction" if args.native else BUILD
    checkout_since, checkout, previous = checkout_context()
    since = requested_since if requested_since is not None else checkout_since
    if since is None:
        parser.error("no checkout found in HEAD reflog, pass --since")

    try:
        with (log_dir / ".ninja_log").open() as log:
            log_lines = list(log)
        steps = list(compilations(log_lines, since))
        objects = {obj for _, obj in steps}
        counts = Counter(group(obj) for _, obj in steps)
        print(f"Since {datetime.fromtimestamp(since, timezone.utc).isoformat()} | "
              f"{len(steps)} compiles (library {counts['library']}, tests {counts['tests']}, "
              f"other {counts['other']}) | {len(steps) - len(objects)} repeats | "
              f"{sum(ms for ms, _ in steps) / 1000:.1f}s summed elapsed")
        for ms, obj in sorted(steps, reverse=True)[:3]:
            print(f"  {ms / 1000:.1f}s  {obj.removeprefix('CMakeFiles/')}")
        if objects:
            file_mtimes = {}
            header_paths = touched_headers(since, file_mtimes)
            dependencies, header_counts = dependency_fanout(objects, header_paths, log_dir)
            stale = potential_stale_objects(
                log_lines, since, dependencies, tracked_source_headers(), file_mtimes)
            if stale:
                print("  Potential stale objects (dependency changed during latest compile):")
                for obj, path, mtime_ns, start_ns, end_ns in sorted(stale):
                    object_path = Path(obj)
                    if not object_path.is_absolute():
                        object_path = BUILD / object_path
                    print(f"    {object_path} <- {ROOT / path} "
                          f"(dependency mtime_ns {mtime_ns}, "
                          f"compile window {start_ns}..{end_ns})")
            for label, entries in leads(header_counts, changed_headers(checkout if requested_since is None else None)):
                for path, count in entries:
                    print(f"  {count} compiled dependents  {path} ({label})")

            print("  Ninja dependency snapshot is indicative and may be incomplete during a build.")
            if requested_since is not None and checkout_since is not None and since < checkout_since:
                print("  Path origin counts skipped (--since predates the latest checkout).")
            else:
                path_sets = changed_paths(checkout, previous)
                if path_sets is None:
                    print("  Path origin counts unavailable (checkout reflog endpoints or Git diff unavailable).")
                else:
                    inherited, worker = path_sets
                    overlap = overlap_counts(objects, dependencies, inherited, worker)
                    print(f"  Distinct compiled objects by dependency path: {len(objects)} "
                          f"({len(dependencies)} with Ninja dependency records)")
                    print(f"    previous slot tip -> checkout only: {overlap['inherited only']}")
                    print(f"    worker edits only: {overlap['worker only']}")
                    print(f"    both: {overlap['both']}")
                    print(f"    neither: {overlap['neither']}")
    except (OSError, subprocess.CalledProcessError, ValueError, OverflowError) as error:
        parser.error(str(error))


if __name__ == "__main__":
    main()
