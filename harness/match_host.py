"""Compare harness/host with the pinned Civ6 executable, function by function.

Each `// Linux Civ6 VA 0x...` tag names a definition's address in Civ6. Civ6
builds most libraries with -Os. Data and Localization use the same -O1 as XP2.
SMALL and NORMAL below list which files use which.

Relocations are checked, never skipped. An exported symbol must resolve to its
address in Civ6. A literal must have the same bytes. A local function must
match in turn, and local storage must use one Civ6 address throughout a file.
"""
import argparse
from collections import defaultdict
from concurrent.futures import ThreadPoolExecutor
import difflib
import mmap
from pathlib import Path
import re
import shlex
import struct
import subprocess
import sys

import sqlite
import tbb

ROOT = Path(__file__).resolve().parents[1]
HOST = ROOT / "harness/host"
WORK = ROOT / "target/cpp/harness/match"
CIV6 = ROOT.parent / "c6-assets-linux/Civ6"
sys.path[:0] = [str(ROOT / "tools"), str(ROOT / "tools/reconstruction")]
from eastl_flags import INCLUDE  # noqa: E402
from host_audit import EXECUTABLE_SHA256, TAG, sha256  # noqa: E402
from match_elf import DISP, RELA, Elf, Object, abi_peer, shared_span  # noqa: E402

SMALL = {"Platform", "Math", "Crypto", "Path", "Serialization", "Windows", "ASL", "String", "AutoArchive", "Database"}
# Inline functions that only files built with -O1 emitted.
NORMAL = {"Platform/AtomicLock.cpp", "Platform/SpinLock.cpp", "String/Buffer.cpp", "String/Temp.cpp", "String/BasicTTranslate.cpp"}
GOT_LOADS = (9, 41, 42)
EASTL = []


class Civ6(Elf):
    def __init__(self, path):
        if sha256(path) != EXECUTABLE_SHA256:
            raise SystemExit(f"{path} is not the pinned Civ6 executable")
        with path.open("rb") as stream:
            super().__init__(mmap.mmap(stream.fileno(), 0, access=mmap.ACCESS_READ), 2)
        self.addresses = {}
        self.sizes = {}
        dynamic = list(self.symbols(self.named[".dynsym"]))
        for sym in dynamic:
            if sym.section:
                self.addresses[sym.name] = sym.value
                if sym.info & 15 == 2 and sym.size:
                    self.sizes[sym.value] = sym.size
        slots = {}
        self.got = {}
        self.tls = {}
        for table in (".rela.dyn", ".rela.plt"):
            for address, info, _ in self.entries(self.named[table], RELA):
                if info & 0xffffffff == 18:
                    self.tls[dynamic[info >> 32].name] = address
                if info & 0xffffffff in (6, 7):
                    slots[address] = dynamic[info >> 32].name
                    self.got[dynamic[info >> 32].name] = address
        self.plt = {}
        for table in (".plt", ".plt.got"):
            sec = self.named[table]
            for start in range(0, sec.size, sec.stride or 8):
                pos = sec.offset + start
                if self.data[pos:pos + 2] == b"\xff\x25":
                    address = sec.address + start
                    slot = address + 6 + DISP.unpack_from(self.data, pos + 2)[0]
                    if slot in slots:
                        self.plt[slots[slot]] = address

    def bytes_at(self, address, size):
        for sec in self.sections:
            if sec.flags & 2 and sec.kind != 8 and sec.address <= address and address + size <= sec.address + sec.size:
                pos = sec.offset + address - sec.address
                return self.data[pos:pos + size]
        return b""

    def end(self, address):
        """Local functions have no symbol. Their unwind entry gives the size."""
        if not hasattr(self, "unwind"):
            table = subprocess.run(["readelf", "--debug-dump=frames-interp", "-W", self.path], text=True,
                                   errors="replace", stdout=subprocess.PIPE, stderr=subprocess.DEVNULL).stdout
            self.unwind = {int(a, 16): int(b, 16) for a, b in re.findall(r"pc=([0-9a-f]+)\.\.([0-9a-f]+)", table)}
        return self.unwind.get(address, address)

    path = str(CIV6)


class File:
    """One compiled source and the Civ6 addresses its local storage must use."""

    def __init__(self, image, path):
        self.image = image
        self.object = Object(path)
        self.storage = {}
        self.proven = {}

    def compare(self, sym, address, size):
        expected = self.image.bytes_at(address, size)
        self.function = sym, address
        actual = bytearray(self.object.code(sym))
        problems = []
        skipped = self.thread_storage(sym, address, actual, expected, problems)
        for rel in self.object.relocations[sym.section]:
            offset = rel.offset - sym.value
            if not 0 <= offset <= len(actual) - 4 or offset in skipped:
                continue
            if offset + 4 > len(expected):
                problems.append(f"+{offset:#x} beyond the original")
                continue
            seen = address + offset - rel.addend + DISP.unpack_from(expected, offset)[0]
            target = self.target(rel, seen, actual, expected, offset)
            if isinstance(target, str):
                problems.append(f"+{offset:#x} {target}")
            else:
                DISP.pack_into(actual, offset, target + rel.addend - address - offset)
        return bytes(actual) == expected and not problems, problems, bytes(actual)

    def thread_storage(self, sym, address, actual, expected, problems):
        """The linker turns each __tls_get_addr call into a load through the variable's GOT slot."""
        skipped = set()
        for rel in self.object.relocations[sym.section]:
            start = rel.offset - sym.value - 4
            if rel.kind != 19 or not 0 <= start <= len(actual) - 16:
                continue
            if rel.symbol.name not in self.image.tls:
                problems.append(f"+{start:#x} no thread slot for {rel.symbol.name}")
                continue
            slot = self.image.tls[rel.symbol.name] - (address + start + 16)
            actual[start:start + 16] = b"\x64\x48\x8b\x04\x25\0\0\0\0\x48\x03\x05" + DISP.pack(slot)
            skipped |= {start + 4, start + 12}
        return skipped

    def target(self, rel, seen, actual, expected, offset):
        image, sym = self.image, rel.symbol
        if rel.kind in GOT_LOADS:
            # The linker turns a GOT load of a local symbol into an LEA.
            if sym.name in image.addresses and actual[offset - 2] == 0x8b and expected[offset - 2] == 0x8d:
                actual[offset - 2] = 0x8d
                return image.addresses[sym.name]
            return image.got.get(sym.name, f"no GOT slot for {sym.name}")
        if rel.kind not in (2, 4):
            return f"unsupported relocation {rel.kind}"
        if sym.info >> 4 and sym.name in image.addresses:
            return image.addresses[sym.name]
        if sym.info >> 4 and sym.name in image.plt:
            return image.plt[sym.name]
        peer = abi_peer(sym.name)
        if peer in image.addresses and (not sym.section or shared_span(self.object.functions, sym.name, peer)):
            # Complete and base constructors share one body when a class has no
            # virtual bases, as here. Civ6 may export only one of the names.
            return image.addresses[peer]
        if sym.name == "__dso_handle":
            place = self.storage.setdefault(sym.name, seen)
            return seen if place == seen else "__dso_handle moved"
        section = self.object.sections[sym.section] if 0 < sym.section < len(self.object.sections) else None
        if section is None:
            return f"{sym.name} is not in Civ6"
        literal = self.object.literal(sym) if rel.addend == -4 else None
        if literal:
            return seen if image.bytes_at(seen, len(literal)) == literal else f"literal {literal[:40]!r} differs"
        if section.flags & 32 and section.stride == 1 and sym.info & 15 == 3 and not self.object.relocations.get(sym.section):
            # The end of a string ("true" + 4) is given as an offset into its section.
            strings = self.object.data[section.offset:section.offset + section.size]
            at = sym.value + rel.addend + 4
            start = strings.rfind(b"\0", 0, at) + 1
            literal = strings[start:strings.index(b"\0", at) + 1]
            place = seen + rel.addend + 4 - (at - start)
            return seen if image.bytes_at(place, len(literal)) == literal else f"literal {literal[:40]!r} differs"
        if section.flags & 4:
            return seen if self.local(sym, seen) else f"local function {sym.name or section.name} differs"
        if section.name.startswith((".bss", ".data")):
            # Record where the file's storage lives in Civ6, then require it everywhere.
            place = self.storage.setdefault((section.name, sym.value), seen)
            if place != seen:
                return f"storage {section.name} moved from {place:#x} to {seen:#x}"
            if section.kind != 8:
                pos = section.offset + sym.value
                size = sym.size or section.size
                if not self.object.relocations.get(sym.section) and image.bytes_at(seen, size) != self.object.data[pos:pos + size]:
                    return f"initial value of {section.name} differs"
            return seen
        if section.name.startswith(".rodata") and not self.object.relocations.get(sym.section):
            data = self.object.data[section.offset + sym.value:section.offset + section.size]
            return seen if image.bytes_at(seen, len(data)) == data else f"constant {section.name} differs"
        if section.name.startswith(".rodata") and self.jump_table(sym.section, section, sym.value + rel.addend + 4, seen):
            return seen
        return f"cannot check {sym.name or section.name}"

    def jump_table(self, number, section, start, seen):
        """Each entry is the distance from the table to a label in the function."""
        function, address = self.function
        entries = [r for r in self.object.relocations[number] if r.offset >= start]
        if not entries or [r.offset for r in entries] != list(range(start, section.size, 4)):
            return False
        for rel in entries:
            place = rel.offset - start
            label = rel.symbol.value + rel.addend - place - function.value
            data = self.image.bytes_at(seen + place, 4)
            if rel.kind != 2 or rel.symbol.section != function.section or len(data) != 4:
                return False
            if seen + DISP.unpack(data)[0] != address + label:
                return False
        return True

    def local(self, sym, address):
        """Prove a function Civ6 does not export. Recursion may assume itself."""
        key = sym.section, sym.value, address
        if key not in self.proven:
            self.proven[key] = True
            symbols = [s for group in (self.object.functions.values()) for s in group
                       if s.section == sym.section and (sym.info & 15 == 3 or s.value == sym.value)]
            size = self.image.sizes.get(address) or self.image.end(address) - address
            caller = self.function
            self.proven[key] = len(symbols) >= 1 and size > 0 and self.compare(symbols[0], address, size)[0]
            self.function = caller
        return self.proven[key]


def eastl():
    """Civ6 links EASTL statically, frees through its own allocator::deallocate and has older containers."""
    edits = {
        "allocator.h": [(r"\t\tinline void allocator::deallocate\(void\* p, size_t\)\n\t\t\{.*?\n\t\t\}\n", "", 1)],
        "vector.h": [(r"if\(EASTL_LIKELY\(n\)\)", "if(n)", 1)],
        "internal/hashtable.h": [(r"DoInsertKey\((true|false)_type, const key_type& key\)", r"DoInsertKey(const key_type& key, \1_type)", 4)],
        "hash_map.h": [(r"DoInsertKey\((true|false)_type\(\), (key|eastl::move\(key\))\)", r"DoInsertKey(\2, \1_type())", 6)],
    }
    root = WORK / "eastl"
    for name, changes in edits.items():
        text = (INCLUDE / "EASTL" / name).read_text()
        for pattern, replacement, expected in changes:
            text, count = re.subn(pattern, replacement, text, flags=re.S)
            if count != expected:
                raise SystemExit(f"Unexpected EASTL {name}: {pattern}")
        path = root / "EASTL" / name
        path.parent.mkdir(parents=True, exist_ok=True)
        if not path.exists() or path.read_text() != text:
            path.write_text(text)
    return ["-isystem", str(root), "-DEASTL_DLL=0"]


def compile_file(source):
    if source.is_relative_to(HOST):
        name = source.relative_to(HOST)
        output_name = name
        family = name.parts[0]
    else:
        name = source.relative_to(ROOT / "src")
        output_name = Path("shared") / name
        family = "String" if name.parts[:3] == ("CivTech", "Libs", "String") else name.parts[0]
    level = "-Os" if family in SMALL and str(name) not in NORMAL else "-O1"
    output = WORK / output_name.with_suffix(".o")
    output.parent.mkdir(parents=True, exist_ok=True)
    text = (ROOT / "target/cpp/reconstruction.ninja").read_text()
    command = shlex.split(re.search(r"^compiler = (.*)$", text, re.M)[1])
    command = [flag for flag in command if flag != "-DEASTL_DLL=1"]
    # Host definitions take the place of XP2 ones with the same include path.
    done = subprocess.run([command[0], "-I", str(HOST), *EASTL, "-isystem", str(tbb.INCLUDE), "-isystem", str(sqlite.INCLUDE), *command[1:], level, "-fno-aligned-allocation", "-fno-strict-aliasing", "-g", "-fPIC", "-ffunction-sections",
                           "-fdata-sections", "-c", str(source), "-o", str(output)],
                          text=True, capture_output=True)
    return output, done.stderr if done.returncode else ""


def tags(source):
    """Addresses tagged in a source and the .inl files beside it."""
    for path in (source, source.with_suffix(".inl")):
        if path.exists():
            for line in path.read_text().splitlines():
                if match := TAG.match(line):
                    yield from (int(a, 16) for a in re.findall(r"0x[0-9a-fA-F]+", match[1]))


def listing(code, address):
    raw = WORK / "listing.bin"
    raw.write_bytes(code)
    text = subprocess.run(["objdump", "-D", "-b", "binary", "-m", "i386:x86-64", "-Mintel", "--no-show-raw-insn",
                           f"--adjust-vma={address:#x}", str(raw)], text=True, capture_output=True).stdout
    return [re.sub(r"^\s*[0-9a-f]+:\s*", "", line) for line in text.splitlines()[7:]]


def main():
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("sources", nargs="*", type=Path)
    parser.add_argument("--diff", type=int, default=0, metavar="N", help="show the first N instruction diffs")
    parser.add_argument("-j", type=int, default=6)
    args = parser.parse_args()
    sources = [p.resolve() for p in args.sources] or [
        *sorted(HOST.rglob("*.cpp")),
        ROOT / "src/CivTech/Libs/String/Common/String_Tokenizer.cpp",
    ]
    EASTL[:] = eastl()
    tbb.fetch()
    sqlite.fetch()
    image = Civ6(CIV6)
    names = defaultdict(list)
    for name, address in image.addresses.items():
        names[address].append(name)
    with ThreadPoolExecutor(args.j) as pool:
        built = list(pool.map(compile_file, sources))
    total = matched = shown = 0
    for source, (output, error) in zip(sources, built):
        if error:
            print(f"{source.relative_to(ROOT)} does not compile\n{error[:3000]}")
            total += 1
            continue
        file = File(image, output)
        for address in tags(source):
            total += 1
            found = [n for n in names[address] if n in file.object.functions]
            if not found or address not in image.sizes:
                print(f"{address:#x} missing {names[address][:2]}")
                continue
            sym = file.object.functions[found[0]][0]
            same, problems, linked = file.compare(sym, address, image.sizes[address])
            matched += same
            if same:
                continue
            print(f"{address:#x} differs {found[0]} {image.sizes[address]}/{sym.size} {'; '.join(problems)}"[:600])
            if shown < args.diff:
                shown += 1
                diff = difflib.unified_diff(listing(image.bytes_at(address, image.sizes[address]), address),
                                            listing(linked, address), "Civ6", "C++", lineterm="", n=2)
                print("\n".join(list(diff)[2:400]))
    print(f"{matched} of {total} match")
    return matched != total


if __name__ == "__main__":
    sys.exit(main())
