"""Compare a committed C++ checkout with freshly executed Linux native oracles."""

import argparse
import fcntl
import hashlib
import itertools
import json
import os
from pathlib import Path
import re
import shutil
import subprocess
import sys
import tempfile


PROFILES = {
    "random": (
        3072,
        "4db8391bab4af69f6dab24a4d7a8b8681634f7ed7585363015d1b3ea5e6677eb",
        "d0a0c69c024087638cc270f98f0da193edf8112eadb4f08b87a4f58ecc886706",
    ),
    "geometry": (
        7985,
        "dd3c9582e24de2281491ac906213ec92ac230285d6fcf396fbcfac6c1ce1d03b",
        "ea1405995e5dc05c008589a4a1dc9c2f1ec4e0b1ef88f214fe02224bed8daaf2",
    ),
}
NATIVE_FILES = {
    "Civ6": "106d4986567cf60aad787dfac990d089e41775e04b5f40e073f59a3a8ffe74f4",
    "libGameCore_XP2.so": "a0b6611f45ed28fa7bf6e18d608cafddbdd5b1c20cfd880cb50937af731c1faa",
}
NUMERIC_ROW = re.compile(rb"^-?\d+(?: |$)")
TIMEOUT_SECONDS = 300


def require(condition, message):
    if not condition:
        raise ValueError(message)


def sha256(path):
    digest = hashlib.sha256()
    with path.open("rb") as stream:
        for chunk in iter(lambda: stream.read(1024 * 1024), b""):
            digest.update(chunk)
    return digest.hexdigest()


def unique_keys(pairs):
    result = {}
    for key, value in pairs:
        require(key not in result, f"Duplicate JSON key {key!r}")
        result[key] = value
    return result


def load_json(path):
    return json.loads(path.read_text(encoding="utf-8"), object_pairs_hook=unique_keys)


class Run:
    def __init__(self, directory):
        self.directory = directory
        self.env = {
            key: value
            for key, value in os.environ.items()
            if not key.startswith(("LD_", "C6_"))
        }
        self.report = {
            "environment": "inherited except LD_* and C6_*, with explicit overrides",
            "commands": [],
            "files": {},
            "revisions": {},
            "profiles": {},
            "status": "running",
        }
        self.save()

    def save(self):
        pending = self.directory / "report.json.tmp"
        pending.write_text(json.dumps(self.report, indent=2) + "\n", encoding="utf-8")
        pending.replace(self.directory / "report.json")

    def pin(self, path, expected=None):
        digest = sha256(path)
        entry = {"sha256": digest}
        if expected is not None:
            entry["expected_sha256"] = expected
        self.report["files"][str(path)] = entry
        require(expected is None or digest == expected, f"{path}: expected {expected}, got {digest}")
        return digest

    def command(self, name, argv, *, cwd=None, env=None, input_path=None):
        cwd = cwd or self.directory
        env = env or {}
        argv = [str(arg) for arg in argv]
        executable = shutil.which(argv[0], path=self.env.get("PATH"))
        require(executable is not None, f"Executable unavailable: {argv[0]}")
        argv[0] = os.path.abspath(executable)
        stdout = self.directory / f"{name}.stdout"
        stderr = self.directory / f"{name}.stderr"
        entry = {
            "argv": argv,
            "cwd": str(cwd),
            "environment_overrides": env,
            "stdin": str(input_path) if input_path is not None else None,
            "stdout": stdout.name,
            "stderr": stderr.name,
        }
        self.report["commands"].append(entry)
        self.save()
        try:
            with (
                (input_path or Path(os.devnull)).open("rb") as stdin,
                stdout.open("wb") as out,
                stderr.open("wb") as err,
            ):
                result = subprocess.run(
                    argv, cwd=cwd, env=self.env | env, stdin=stdin, stdout=out,
                    stderr=err, timeout=TIMEOUT_SECONDS,
                )
            entry["returncode"] = result.returncode
        finally:
            for path in (stdout, stderr):
                if path.exists():
                    self.pin(path)
            self.save()
        require(result.returncode == 0, f"{name} exited {result.returncode}; see {stderr}")
        return stdout

    def revision(self, name, repo):
        root = self.command(f"{name}-git-root", ["git", "-C", repo, "rev-parse", "--show-toplevel"])
        require(Path(root.read_text().strip()).resolve() == repo, f"Expected Git checkout at {repo}")
        revision = self.command(f"{name}-git-head", ["git", "-C", repo, "rev-parse", "HEAD"])
        self.report["revisions"][name] = {"path": str(repo), "head": revision.read_text().strip()}

    def clean(self, repo, stage):
        status = self.command(
            f"cpp-git-status-{stage}",
            ["git", "-C", repo, "status", "--porcelain=v1", "--untracked-files=all"],
        )
        require(not status.read_bytes(), f"C++ checkout must be clean; see {status}")


def gate_runtime(run, research, assets, manifests):
    gate = research / "tools/linux/runtime-gate.json"
    run.pin(gate)
    runtime_files = load_json(gate)
    require(isinstance(runtime_files, dict) and len(runtime_files) == 9, "Expected nine runtime pins")
    require(all(NATIVE_FILES.get(name, digest) == digest for name, digest in runtime_files.items()),
            "Runtime gate disagrees with a fixed native file pin")
    for name, digest in (runtime_files | NATIVE_FILES).items():
        relative = Path(name)
        require(not relative.is_absolute() and ".." not in relative.parts, f"Invalid runtime path {name!r}")
        require(isinstance(digest, str) and re.fullmatch(r"[0-9a-f]{64}", digest), f"Invalid pin for {name!r}")
        run.pin(assets / relative, digest)

    sysroot = research / "target/linux/sysroot/usr/lib/x86_64-linux-gnu"
    env = {"LD_LIBRARY_PATH": f"{sysroot}:{assets}"}
    ldd = run.command("native-ldd", ["ldd", assets / "Civ6"], env=env)
    dependencies = {}
    for line in ldd.read_text().splitlines():
        line = line.strip()
        match = re.fullmatch(r"(?:[^/]+? => )?(.+?)\s+\(0x[0-9a-fA-F]+\)", line)
        require(match is not None, f"Unresolved or unexpected ldd entry {line!r}")
        if match[1] == "linux-vdso.so.1":
            continue
        path = Path(match[1])
        require(path.is_absolute(), f"Unresolved ldd dependency {line!r}")
        path = path.resolve(strict=True)
        require(path.name not in dependencies, f"Duplicate ldd dependency {path.name!r}")
        dependencies[path.name] = run.pin(path)
    run.report["runtime_dependencies"] = dependencies
    require(len(dependencies) == 29, f"Expected 29 ldd dependencies, got {len(dependencies)}")
    for profile, manifest in manifests.items():
        expected = manifest["configuration"]["runtime_dependencies"]
        require(isinstance(expected, dict) and len(expected) == 29, f"Invalid {profile} dependency pins")
        for name in sorted(dependencies.keys() | expected.keys()):
            require(dependencies.get(name) == expected.get(name),
                    f"{profile} ldd {name}: expected {expected.get(name)}, got {dependencies.get(name)}")
    return env


def focused_inputs(profile):
    if profile == "random":
        for bound in range(65536):
            seed = (bound * 0x9E3779B9) & 0xFFFFFFFF
            yield f"0 0 {bound} {seed} 0 0 0 1"
    elif profile == "neighbors":
        for width, height in ((44, 26), (84, 54)):
            for y in range(height):
                for x in range(width):
                    for direction in range(-1, 6):
                        yield f"2 {width} {height} 1 0 {x} {y} {direction}"
    else:
        for width, height in ((44, 26), (84, 54)):
            for target_x, target_y in ((0, 0), (width - 1, height - 1), (width // 2, height // 2)):
                for y in range(height):
                    for x in range(width):
                        yield f"1 {width} 1 {x} {y} {target_x} {target_y}"


def execute_native(run, name, host, cwd, env, input_path):
    lock_path = Path(f"/tmp/c6-decomp-native-{os.getuid()}.lock")
    fd = os.open(lock_path, os.O_CREAT | os.O_NOFOLLOW | os.O_RDWR, 0o600)
    with os.fdopen(fd, "rb") as lock:
        fcntl.flock(lock, fcntl.LOCK_EX)
        return run.command(f"{name}-native", [host], cwd=cwd, env=env, input_path=input_path)


def compare_rules(run, repo, research, assets, loader_env, executable):
    import rules

    name = "rules"
    result = run.report["profiles"][name]
    candidate = executable.with_name("check_rules")
    candidate_hash = run.pin(candidate)
    run.pin(repo / "tests/rules.py")
    catalog = research / ("artifacts/linux-research-batch/frozen-6321bbe/source/"
                          "artifacts/native-research-batch-1/rules/gameplay.sqlite")
    run.pin(catalog, "c880adaedcfd6da7808302b3b76bb9cad7d3188b35ae78e780cff7b56e04477e")
    host, env, expected = rules.prepare(run, research, assets, loader_env)
    run.pin(host, NATIVE_FILES["Civ6"])
    inputs = [" ".join(map(str, row)) for row in rules.rows()]
    result["rows"] = len(inputs)
    input_path = run.directory / "rules.input"
    input_path.write_text("\n".join(inputs) + "\n")
    run.pin(input_path)
    execute_native(run, name, host, run.directory, env, input_path)
    run.pin(run.directory / "initial.json")
    run.pin(expected)
    actual = run.command("rules-candidate", [candidate, catalog], input_path=input_path)
    run.pin(candidate, candidate_hash)
    want = expected.read_bytes().splitlines(keepends=True)
    got = actual.read_bytes().splitlines(keepends=True)
    # The native fixture appends one header per collection and one line per definition.
    catalog_lines = want[len(inputs):]
    headers = [line for line in catalog_lines if re.match(rb"^[A-Za-z]+ [0-9]+ ", line)]
    definitions = sum(int(line.split()[1]) for line in headers)
    require(len(headers) == 18 and definitions == 1188 and len(catalog_lines) == len(headers) + definitions,
            f"unexpected catalog output: {len(headers)} collections, {definitions} rows, "
            f"{len(catalog_lines)} lines")
    result.update(collections=len(headers), definitions=definitions)
    inputs.extend("catalog " + line.split(maxsplit=1)[0].decode() for line in catalog_lines)
    for index, (row, left, right) in enumerate(itertools.zip_longest(inputs, want, got), 1):
        if left != right:
            result["mismatch"] = {"line": index, "input": row, "expected": repr(left), "actual": repr(right)}
            raise ValueError(f"rules row {index}: input {row!r}, expected {left!r}, actual {right!r}")
    result["status"] = "passed"
    print(f"rules: {result['rows']} numeric rows, {len(headers)} collections and "
          f"{definitions} definitions matched", flush=True)


def compare(run, profile, focused, inputs, oracle, executable, assets, loader_env):
    name = f"{profile}-focused" if focused else profile
    if focused:
        count = {"random": 65536, "geometry": 17040, "neighbors": 39760}[profile]
        input_hash, native_hash = None, None
    else:
        count, input_hash, native_hash = PROFILES[profile]
    result = run.report["profiles"].setdefault(name, {})
    result["rows"] = count
    require(len(inputs) == count, f"{name}: expected {count} input rows, got {len(inputs)}")
    require(all(isinstance(row, str) and row and "\n" not in row and "\r" not in row for row in inputs),
            f"{name}: invalid input row")
    input_path = run.directory / f"{name}.input"
    input_path.write_bytes(("\n".join(inputs) + "\n").encode("utf-8"))
    run.pin(input_path, input_hash)

    cwd = run.directory / f"{name}-native-work"
    cwd.mkdir()
    env = loader_env | {
        "LD_PRELOAD": str(oracle),
        f"C6_{profile.upper()}_GAMECORE": str(assets / "libGameCore_XP2.so"),
    }
    native = execute_native(run, name, assets / "Civ6", cwd, env, input_path)
    run.pin(native, native_hash)
    expected_rows = [row for row in native.read_bytes().splitlines(keepends=True) if NUMERIC_ROW.match(row)]
    require(len(expected_rows) == count, f"{name}: expected {count} numeric native rows, got {len(expected_rows)}")
    require(all(row.endswith(b"\n") for row in expected_rows), f"{name}: unterminated native row")
    expected = run.directory / f"{name}.expected"
    expected.write_bytes(b"".join(expected_rows))
    run.pin(expected)

    mode = "geometry" if profile == "neighbors" else profile
    actual = run.command(f"{name}-candidate", [executable, mode], input_path=input_path)
    actual_bytes = actual.read_bytes()
    if actual_bytes != b"".join(expected_rows):
        for index, (input_row, want, got) in enumerate(itertools.zip_longest(
            inputs, expected_rows, actual_bytes.splitlines(keepends=True)
        ), start=1):
            if want != got:
                result["mismatch"] = {"line": index, "input": input_row, "expected": repr(want), "actual": repr(got)}
                raise ValueError(f"{name} row {index}: input {input_row!r}, expected {want!r}, actual {got!r}")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("executable", type=Path)
    parser.add_argument("output_directory", type=Path)
    parser.add_argument("--focused", action="store_true", help="also compare generated exhaustive sweeps")
    args = parser.parse_args()
    repo = Path(__file__).resolve().parents[1]
    research = Path(os.environ.get("C6_RE_DIR", repo.parent / "c6-re")).resolve()
    assets = Path(os.environ.get("C6_ASSETS_DIR", repo.parent / "c6-assets-linux")).resolve()
    args.output_directory.mkdir(parents=True, exist_ok=True)
    run = Run(Path(tempfile.mkdtemp(prefix="native-", dir=args.output_directory.resolve())))
    print(f"Native parity artifacts: {run.directory}", flush=True)
    errors = (OSError, ValueError, KeyError, TypeError, subprocess.SubprocessError)
    failed = False
    completed = False
    try:
        require(args.executable.is_absolute(), "The C++ executable must be an absolute path")
        executable = args.executable.resolve(strict=True)
        executable_hash = run.pin(executable)
        run.revision("cpp", repo)
        run.clean(repo, "before")
        run.revision("research", research)

        evidence = research / "evidence/linux"
        manifests = {}
        for profile in PROFILES:
            path = evidence / f"{profile}-parity.json"
            run.pin(path)
            manifests[profile] = load_json(path)
        loader_env = gate_runtime(run, research, assets, manifests)

        profiles = list(PROFILES)
        if args.focused:
            profiles.append("neighbors")
        for profile in profiles:
            try:
                source = research / f"native/linux/{profile}_oracle.c"
                if profile == "neighbors":
                    source = repo / "tests/neighbors.c"
                oracle = run.directory / f"{profile}_oracle.so"
                run.pin(source)
                run.command(f"{profile}-build", ["cc", "-shared", "-fPIC", "-Wall", "-Wextra", "-Werror",
                                                    source, "-ldl", "-o", oracle])
                run.pin(oracle)
            except errors as error:
                run.report["profiles"][profile] = {"status": "failed", "error": str(error)}
                print(f"{profile}: {error}", file=sys.stderr)
                failed = True
                continue

            modes = [False] if profile in PROFILES else []
            if args.focused:
                modes.append(True)
            for focused in modes:
                name = f"{profile}-focused" if focused else profile
                result = run.report["profiles"].setdefault(name, {})
                try:
                    if focused:
                        inputs = list(focused_inputs(profile))
                    elif profile == "random":
                        inputs = [entry["input"] for entry in manifests[profile]["corpus"]]
                    else:
                        source = evidence / "geometry-parity.jsonl"
                        run.pin(source)
                        inputs = [json.loads(line, object_pairs_hook=unique_keys)["input"]
                                  for line in source.read_text(encoding="utf-8").splitlines()]
                    compare(run, profile, focused, inputs, oracle, executable, assets, loader_env)
                    result["status"] = "passed"
                    print(f"{name}: {len(inputs)} rows matched", flush=True)
                except errors as error:
                    result.update(status="failed", error=str(error))
                    print(error, file=sys.stderr)
                    failed = True
                finally:
                    run.save()
        if args.focused:
            result = run.report["profiles"]["rules"] = {}
            try:
                compare_rules(run, repo, research, assets, loader_env, executable)
            except errors as error:
                result.update(status="failed", error=str(error))
                print(f"rules: {error}", file=sys.stderr)
                failed = True
            finally:
                run.save()
        run.clean(repo, "after")
        head = run.command("cpp-git-head-after", ["git", "-C", repo, "rev-parse", "HEAD"])
        require(head.read_text().strip() == run.report["revisions"]["cpp"]["head"], "C++ revision changed")
        run.pin(executable, executable_hash)
        completed = True
    except errors as error:
        run.report["error"] = str(error)
        print(error, file=sys.stderr)
        failed = True
    finally:
        run.report["status"] = "passed" if completed and not failed else "failed"
        run.save()
    return int(failed)


if __name__ == "__main__":
    sys.exit(main())
