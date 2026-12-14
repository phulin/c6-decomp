"""Find return-only Linux lifetimes and verify compiled replacements.

Discovery is intentionally separate from acceptance. A candidate only passes
when its group supplies matching emitted entry points AND caller probes.
"""
import argparse
from collections import Counter, defaultdict
import json
import os
from pathlib import Path
import re
import subprocess
from tempfile import TemporaryDirectory

from class_assembly import read_tsv
from classification import validate
from inventory import IMAGE, MODULE, ROOT, digest, require
from xp2 import evidence

# Intel listings from class_assembly.py, byte-checked against the pinned ELF.
LISTING = "504cd54984d83236a92b564a6f1bd6462f64804a47f1ee16fde1ac9de6b75bbf"
ABI = re.compile(r"(C[12]|D[012])(?:I\w+E)?E\w+$")


def objdump(path, *flags):
    return subprocess.check_output(["objdump", *flags, path], text=True)


class Native:
    def __init__(self):
        self.folder = evidence()
        self.image = IMAGE if IMAGE.exists() else self.folder.parents[2] / IMAGE.parent.name / IMAGE.name
        require(digest(self.image) == MODULE, "wrong XP2 image")
        symbols = self.folder.parent / "graph/symbols.tsv"
        validate(symbols)
        self.symbols = defaultdict(list)
        for row in read_tsv(symbols):
            self.symbols[row["rva"]].append(row["symbol"])
        self.raw = defaultdict(list)
        for line in objdump(self.image, "-t").splitlines():
            cols = line.split()
            if len(cols) == 6 and cols[2:4] == ["F", ".text"]:
                self.raw[hex(int(cols[0], 16))].append((cols[5], int(cols[4], 16)))
        meta = json.loads((self.folder / "assembly.json").read_text())
        listing = self.folder / "assembly.txt"
        require(meta["sha256"] == MODULE and digest(listing) == meta["listing"] == LISTING,
                "wrong XP2 GNU objdump cache")
        self.index = meta["index"]
        self.data = listing.read_bytes()

    def body(self, address):
        pos, length = self.index[address]
        text = self.data[pos:pos + length].decode()
        require(text.startswith(f"    {address}: ") and text.endswith("\n"),
                f"{address}: wrong assembly extent")
        return tuple(" ".join(line.split(": ", 1)[1].split()) for line in text.splitlines())

    def variant(self, address):
        symbols = self.raw[address]
        require(symbols, f"{address}: missing ELF symbol")
        variants = set()
        for name, size in symbols:
            match = ABI.search(name)
            require(match and name.startswith("_ZN") and size == 1, f"{address}: ambiguous ABI or extent")
            variants.add(match[1])
        require(variants <= {"C1", "C2"} or variants <= {"D1", "D2"},
                f"{address}: deleting or mixed ABI variants")
        require(self.body(address) == ("ret",), f"{address}: nonempty native lifetime")
        return tuple(sorted(variants))

    def ordinary_pair(self, address, owner, method):
        """Require both empty base and complete entries for a non-template owner."""
        parts = owner.split("::")
        require(all(re.fullmatch(r"[A-Za-z_]\w*", part, re.ASCII) for part in parts)
                and method in (parts[-1], "~" + parts[-1]), f"{address}: unsupported lifetime")
        variants = ("C1", "C2") if method == parts[-1] else ("D1", "D2")
        require(self.variant(address) == variants, f"{address}: unexpected ABI")
        prefix = "_ZN" + "".join(str(len(part)) + part for part in parts)
        aliases = [prefix + variant + "Ev" for variant in variants]
        require(sorted(self.raw[address]) == [(sym, 1) for sym in aliases],
                f"{address}: wrong native aliases")
        return aliases


def eastl_flags():
    build = ROOT / os.environ.get("C6_BUILD", "target/cpp")
    flags = build / "eastl-probe-flags.txt"
    require(flags.is_file(), f"Run cmake -S {ROOT} -B {build} to configure EASTL for probes")
    return flags.read_text().splitlines()


def compile_probe(source, include, *, literal=None, compiler=None, flags=(), inspect_object=None):
    """Keep every section, instruction byte and relocation for exact caller comparisons."""
    work = ROOT / "target"
    work.mkdir(exist_ok=True)
    with TemporaryDirectory(dir=work) as tmp:
        path = Path(tmp) / "probe.o"
        subprocess.run([compiler or os.environ.get("CXX", "c++"), "-std=c++20", "-O3", "-DNDEBUG",
                        "-fno-fast-math", "-ffp-contract=off", "-ffunction-sections",
                        *eastl_flags(), *flags, "-I", include, "-x", "c++", "-c", "-o", path, "-"],
                       input=source, text=True, check=True)
        if inspect_object is not None:
            inspect_object(path)
        dump = objdump(path, "-drwt", "-Mintel")
        require("file format elf64-x86-64" in dump, "unsupported compiler target")
        if literal is not None:
            # Retain the symbol binding as well as the PC-relative relocation.
            labels = [line.split() for line in dump.splitlines() if line.endswith(" .LC0")]
            require(len(labels) == 1 and int(labels[0][0], 16) == 0, "missing or offset literal")
            data = objdump(path, "-s", "-j", labels[0][2])
            octets = b"".join(bytes.fromhex(line[6:42]) for line in data.splitlines()
                              if re.match(r"^ [0-9a-f]{4} ", line))
            require(octets == literal + b"\0", "diagnostic string changed")
        entries = {}
        for line in dump.splitlines():
            parts = line.split()
            if len(parts) == 6 and parts[2] == "F":
                require(int(parts[0], 16) == 0 and parts[5] not in entries,
                        f"ambiguous function section: {line}")
                entries[parts[5]] = (parts[3], int(parts[4], 16))
        sections = {}
        for section in dump.split("Disassembly of section ")[1:]:
            name, _, body = section.partition(":\n")
            insns = []
            size = 0
            for line in body.splitlines():
                if not line or line.endswith(">:"):
                    continue
                pc, raw, insn = line.split("\t", 2)
                require(int(pc.rstrip(":"), 16) == size, f"{name}: disassembly gap")
                data = bytes.fromhex(raw)
                size += len(data)
                insns.append((data, " ".join(insn.split())))
            require(name not in sections and insns, f"{name}: ambiguous or empty section")
            sections[name] = (size, tuple(insns))
        result = {}
        for symbol, (name, size) in entries.items():
            require(name in sections and sections[name][0] == size, f"{symbol}: missing or truncated body")
            result[symbol] = sections[name][1]
        return result


def relocated_body(body, targets):
    """Resolve only direct rel32 calls and jumps, retaining all other instruction bytes."""
    result = bytearray()
    for data, instruction in body:
        if data[:1] in (b"\xe8", b"\xe9"):
            relocation = re.search(r" (\w+): R_X86_64_PLT32 (\w+)-0x4$", instruction)
            require(data[1:] == bytes(4) and relocation and int(relocation[1], 16) == len(result) + 1
                    and relocation[2] in targets, f"unexpected transfer: {instruction}")
            delta = targets[relocation[2]] - (len(result) + 5)
            data = data[:1] + delta.to_bytes(4, "little", signed=True)
        else:
            require("R_X86_64_" not in instruction, f"unexpected relocation: {instruction}")
        result.extend(data)
    return bytes(result)


def require_return(body, label):
    # Compiler target instrumentation is permitted only at the entry.
    if body and body[0] == (bytes.fromhex("f3 0f 1e fa"), "endbr64"):
        body = body[1:]
    require(body == ((b"\xc3", "ret"),), f"{label}: expected bare return, found {body}")


def compare_callers(reference, candidate, probes):
    for name in probes:
        require(name in reference and name in candidate, f"{name}: missing caller")
        require(reference[name] == candidate[name], f"{name}: caller bytes or relocations changed")


def scan(native):
    result = Counter()
    for row in read_tsv(ROOT / "docs/scaffold_inventory.tsv"):
        address = row["rva"]
        if native.body(address) == ("ret",):
            try:
                variant = native.variant(address)
            except ValueError:
                continue
            result[variant] += 1
            print(address, "/".join(variant), " | ".join(native.symbols[address]))
    print(f"{sum(result.values()):,} candidate addresses in the original inventory. No edits or approvals.")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--scan", action="store_true", required=True)
    parser.parse_args()
    scan(Native())
