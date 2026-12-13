"""Index checked GNU objdump listings by exact XP2 ELF function extent."""
import csv
import json
import mmap

from inventory import ROOT, IMAGE, MODULE, digest, lines, require

OUT = ROOT / "target/classes"
GRAPH = ROOT / "target/graph"


def read_tsv(path):
    with path.open(newline="") as f:
        yield from csv.DictReader(f, delimiter="\t")


def verify():
    require(digest(IMAGE) == MODULE, "incorrect XP2 image")
    summary = json.loads((GRAPH / "summary.json").read_text())
    require(summary["sha256"] == MODULE, "regenerate the XP2 graph")
    return summary


def listing(rows, extents, image, output):
    # .init, .text and .fini in this pinned ELF have file offset == RVA.
    iterator = iter(sorted(extents.items()))
    start, size = next(iterator)
    end, cursor, pos = start + size, start, output.tell()
    for line in rows:
        parts = line.rstrip().split("\t", 2)
        if len(parts) != 3 or not parts[0].endswith(":"):
            continue
        pc = int(parts[0][:-1], 16)
        if pc >= end:
            require(cursor == end, f"incomplete listing at {start:#x}, stopped at {cursor:#x}")
            yield start, pos, output.tell() - pos
            item = next(iterator, None)
            if item is None:
                return
            start, size = item
            end, cursor, pos = start + size, start, output.tell()
        if pc < start:  # alignment between two symbols
            continue
        raw = bytes.fromhex(parts[1])
        require(pc == cursor and raw and pc + len(raw) <= end and
                image[pc:pc + len(raw)] == raw, f"instruction mismatch at {pc:#x}")
        cursor += len(raw)
        insn = parts[2]
        # Keep branch PCs. Suppress repeated enclosing symbol names on local jumps.
        if insn.startswith("j") and " <" in insn:
            head = insn.partition(" <")[0]
            target = head.split()[-1]
            if target.isalnum() and all(c in "0123456789abcdef" for c in target) and start <= int(target, 16) < end:
                insn = head
        output.write(f"    {pc:#x}: {insn}\n".encode())
    require(cursor == end and next(iterator, None) is None, f"short disassembly at {cursor:#x}")
    yield start, pos, output.tell() - pos


def build():
    summary = verify()
    OUT.mkdir(parents=True, exist_ok=True)
    sizes = {int(r["rva"], 16): int(r["size"]) for r in read_tsv(GRAPH / "symbols.tsv")}
    require(len(sizes) == summary["entries"], "graph symbol count mismatch")
    stream = lines("objdump", "-d", "-w", "-z", "-C", "-Mintel", "-j", ".init", "-j", ".text", "-j", ".fini")
    with IMAGE.open("rb") as f, mmap.mmap(f.fileno(), 0, access=mmap.ACCESS_READ) as data, \
            (OUT / "assembly.tmp").open("wb") as out:
        index = {hex(a): (pos, length) for a, pos, length in listing(stream, sizes, data, out)}
        require(len(index) == len(sizes), "incomplete assembly index")
    path = OUT / "assembly.txt"
    (OUT / "assembly.tmp").replace(path)
    meta = dict(sha256=MODULE, listing=digest(path), index=index)
    (OUT / "assembly.json").write_text(json.dumps(meta))
    print(f"Verified {len(index):,} function extents against XP2")


class Assembly:
    def __init__(self):
        meta = json.loads((OUT / "assembly.json").read_text())
        path = OUT / "assembly.txt"
        require(meta["sha256"] == MODULE and meta["listing"] == digest(path), "stale listing")
        self.index = meta["index"]
        self.file = path.open("rb")

    def body(self, rva):
        pos, length = self.index[hex(rva)]
        self.file.seek(pos)
        return self.file.read(length).decode()


if __name__ == "__main__":
    build()
