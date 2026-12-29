"""Build and run the aligned allocation test with the two XP2 toolchains."""
from pathlib import Path
import subprocess
import sys
from tempfile import TemporaryDirectory

ROOT = Path.cwd()
import lin
from check_windows import build_and_run

SOURCES = [ROOT / 'tests/Platform/AlignedAllocation.cpp',
           ROOT / 'tests/Platform/IntegerTypes.cpp',
           ROOT / 'src/CivTech/Libs/Platform/Common/Platform_Allocators.parts/Allocator.cpp']


def linux(build):
    lib = Path(lin.D) / 'target/clang6/root/usr/lib/x86_64-linux-gnu'
    objects = []
    for source in SOURCES:
        obj = build / (source.stem + '.o')
        subprocess.run([*lin.B, '-O0', '-g0', '-c', source, '-o', obj], check=True)
        objects.append(obj)
    subprocess.run(['cc', *objects, lib / 'libc++.a', lib / 'libc++abi.a',
                    '-Wl,--gc-sections', '-lpthread', '-lm', '-o', build / 'aligned'], check=True)
    subprocess.run([build / 'aligned'], check=True)
    print('Linux passed', flush=True)


def windows(build):
    build_and_run(build, SOURCES)


if __name__ == '__main__':
    with TemporaryDirectory(dir=ROOT / 'un') as temp:
        linux(Path(temp))
        windows(Path(temp))
