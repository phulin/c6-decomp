"""Install and select the open-source EASTL headers for XP2 declaration checks."""
import hashlib
from pathlib import Path
import subprocess
import tarfile

CACHE = Path(__file__).resolve().parents[2] / "target/reconstruction"
VERSION = "3.05.02"
INCLUDE = CACHE / f"EASTL-{VERSION}/include"
SHA256 = "ef837d508c84322db6a329d9bbd9c41481c6e38cf35ea058a8e5a17a82d59dd7"


def xp2_vector(header):
    """XP2 exports mutable iterator overloads of vector and vector_map erase."""
    text = header.read_text()
    # e.g. CivicTypes at 0x21dff10 and 0x27cba80, reversed TechTypes at
    # 0x2829a70. The reverse overloads delegate to the forward overloads.
    for iterator in ("iterator", "reverse_iterator"):
        for args in ("{} position", "{} first, {} last"):
            signature = "erase(" + args.format(iterator, iterator) + ")"
            original = signature.replace(iterator, "const_" + iterator)
            if text.count(original) != 2:  # declaration and definition
                raise ValueError(f"Unexpected EASTL vector signature: {original}")
            text = text.replace(original, signature)
    header.write_text(text)


def eastl_flags(build, include=INCLUDE):
    include = include.absolute()
    if not (include / "EASTL/internal/config.h").is_file():
        raise SystemExit("Run python3 -B tools/reconstruction/eastl_flags.py first")
    # Reuse the configured EABase and build definitions. Keep production
    # EASTL out of the search path to avoid silently mixing two versions.
    flags = (build / "eastl-probe-flags.txt").read_text().splitlines()
    for i, option in enumerate(flags):
        if option == "-isystem" and (Path(flags[i + 1]) / "EASTL/internal/config.h").is_file():
            flags[i + 1] = str(include)
            break
    else:
        raise SystemExit("Missing EASTL include directory in eastl-probe-flags.txt")
    # XP2 DWARF: allocator DIE 0x74856 is empty, eastl_size_t is uint32_t
    # (config.h:1081), and ListBase 0x4b3e728 has only mNode and mAllocator.
    return flags + ["-DEASTL_NAME_ENABLED=0", "-DEASTL_SIZE_T_32BIT=1", "-DEASTL_LIST_SIZE_CACHE=0"]


if __name__ == "__main__":
    CACHE.mkdir(parents=True, exist_ok=True)
    archive = CACHE / f"EASTL-{VERSION}.tar.gz"
    if not archive.exists():
        url = f"https://codeload.github.com/electronicarts/EASTL/tar.gz/refs/tags/{VERSION}"
        partial = archive.with_suffix(".part")
        subprocess.run(["curl", "-fsSL", "--retry", "3", url, "-o", partial], check=True)
        partial.replace(archive)
    if hashlib.sha256(archive.read_bytes()).hexdigest() != SHA256:
        raise SystemExit(f"Wrong SHA-256 for {archive}")
    with tarfile.open(archive) as source:
        source.extractall(CACHE, filter="data")
    for header in ("vector.h", "vector_map.h"):
        xp2_vector(INCLUDE / "EASTL" / header)
    print(INCLUDE)
