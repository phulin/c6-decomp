"""Build the two libraries that make the original game play harness/play.

  audit.so  records every random draw. It is loaded through LD_AUDIT.
  play.so   the shared turn loop and policy. The arena loads it as its policy
            library.
"""
import argparse
from pathlib import Path
import re
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "harness"))
import link  # noqa: E402

SOURCES = (*sorted((ROOT / "harness/play").glob("*.cpp")), *sorted((ROOT / "harness/policies").rglob("*.cpp")),
           ROOT / "tools/gametrace/plugin.cpp")


def symbols(*command):
    return subprocess.run(["nm", *command], check=True, text=True, capture_output=True).stdout.split()


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("library", type=Path, help="the original libGameCore_XP2.so")
    parser.add_argument("output", type=Path, help="folder for audit.so and play.so")
    args = parser.parse_args()
    args.output.mkdir(parents=True, exist_ok=True)
    library = args.library.resolve(strict=True)
    exported = set(symbols("-D", "--defined-only", str(library)))
    objects = []
    for source in SOURCES:
        output = args.output / (source.stem + ".o")
        subprocess.run([*link.compiler(), "-O1", "-g0", "-fPIC", "-I", str(ROOT / "harness"),
                        "-c", str(source), "-o", str(output)], check=True)
        # The game exports only one of each pair of equal constructors.
        for name in set(symbols("--undefined-only", str(output))) - exported:
            twin = re.sub(r"([CD])1E", r"\g<1>2E", name)
            if twin != name and twin in exported:
                subprocess.run(["objcopy", f"--redefine-sym={name}={twin}", str(output)], check=True)
        objects.append(str(output))
    # The policies use more of the C++ library than the game exports. Keep that copy private.
    standard = next((ROOT / "target/clang6/root").rglob("libc++.a")).parent
    subprocess.run(["cc", "-shared", "-Wl,--allow-shlib-undefined", "-Wl,--exclude-libs,ALL", "-o", str(args.output / "play.so"),
                    *objects, str(library), str(standard / "libc++.a"), str(standard / "libc++abi.a"), "-lgcc_s"], check=True)
    subprocess.run(["cc", "-O2", "-fPIC", "-shared", "-o", str(args.output / "audit.so"),
                    str(ROOT / "tools/gametrace/audit.c")], check=True)


if __name__ == "__main__":
    main()
