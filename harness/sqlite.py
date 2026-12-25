"""Fetch and build SQLite 3.18.0, the release compiled into Civ6.

Rows of a query without ORDER BY come back in an order the planner picks, so
the version matters. SQLite is in the public domain. Nothing is kept here.
"""
import hashlib
import os
from pathlib import Path
import subprocess
import urllib.request
import zipfile

ROOT = Path(__file__).resolve().parents[1]
CACHE = ROOT / "target/reconstruction"
INCLUDE = CACHE / "sqlite-3.18.0"
LIBRARY = INCLUDE / "sqlite3.o"
URL = "https://www.sqlite.org/2017/sqlite-amalgamation-3180000.zip"
SHA256 = "1cfb91106650a12840e107db29f2ec4afe3d7f9dc5936770ef53bc3eb6387b6e"
DEFINES = ("-DSQLITE_THREADSAFE=1", "-DSQLITE_ENABLE_FTS5", "-DSQLITE_ENABLE_JSON1")


def fetch():
    archive = CACHE / "sqlite-3.18.0.zip"
    if not archive.exists():
        CACHE.mkdir(parents=True, exist_ok=True)
        with urllib.request.urlopen(URL, timeout=250) as stream:
            data = stream.read()
        if hashlib.sha256(data).hexdigest() != SHA256:
            raise SystemExit("The SQLite archive does not have the expected hash")
        archive.write_bytes(data)
    if not (INCLUDE / "sqlite3.h").exists():
        INCLUDE.mkdir(exist_ok=True)
        with zipfile.ZipFile(archive) as files:
            for name in ("sqlite3.c", "sqlite3.h"):
                (INCLUDE / name).write_bytes(files.read(f"sqlite-amalgamation-3180000/{name}"))
    return INCLUDE


def build():
    fetch()
    if not LIBRARY.exists():
        partial = INCLUDE / "partial.o"
        subprocess.run(["cc", *DEFINES, "-O2", "-g0", "-fPIC", "-w", "-c", str(INCLUDE / "sqlite3.c"), "-o", str(partial)], check=True)
        os.replace(partial, LIBRARY)
    return LIBRARY


if __name__ == "__main__":
    print(build())
