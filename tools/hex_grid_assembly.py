"""Verify XP2 grid instantiations, lifetime callers and the compiled storage contract."""
import re
from hashlib import sha256

from class_assembly import read_tsv
from inventory import ROOT, require
from special_members import Native, compile_probe, objdump

FOLDER = ROOT / "docs/templates/hex_grid"


def calls(native, address, fragments):
    body = native.body(address)
    selected = [op for op in body if op.startswith(("call ", "jmp "))]
    for fragment, count in fragments.items():
        require(sum(fragment in op for op in selected) == count, f"{address}: expected {count} {fragment}")


def verify(native):
    indexes = {row["rva"]: row for row in read_tsv(FOLDER / "addresses.tsv")}
    inventory = {row["rva"] for row in read_tsv(ROOT / "docs/scaffold_inventory.tsv")
                 if row["module"] in {"Hex/DynamicHexGrid", "Hex/HexGridData", "Hex/Functions"}
                 and row["rva"] != "0x2166be0"}
    require(set(indexes) == inventory and len(inventory) == 42, "incomplete grid inventory")
    methods = {r["rva"]: r for r in read_tsv(native.folder / "methods.tsv") if r["rva"] in indexes}
    require(len(methods) == 27, "missing DWARF grid methods")
    for address, row in indexes.items():
        cell, op = row["cell"], row["archetype"]
        symbol, = native.symbols[address]
        require(cell in symbol and "Hex::SquareGridPolicyX_OptionalWrapX" in symbol,
                f"{address}: wrong specialization")
        if address in methods:
            require(cell in methods[address]["owner"] and methods[address]["method"] == row["method"],
                    f"{address}: wrong DWARF owner or method")
        else:
            require(symbol.startswith("void Hex::" + row["method"] + "<"), f"{address}: wrong helper")
        body = native.body(address)
        require(sha256("\n".join(body).encode()).hexdigest() == row["sha256"],
                f"{address}: native instructions changed")
        if op.endswith((".construct", ".destroy")):
            suffix = "C2Ev" if op.endswith(".construct") else "D2Ev"
            require(len(native.raw[address]) == 1 and native.raw[address][0][0].endswith(suffix),
                    f"{address}: wrong lifetime variant")
        if op == "DynamicHexGrid.construct":
            calls(native, address, {"::HexGridData()": 1, "::HeapAllocator()": 1, "InitializeHexGridData": 1})
            require("mov DWORD PTR [rbx+0x20],0x0" in body, "initial capacity")
        elif op == "DynamicHexGrid.resize":
            calls(native, address, {"ReleaseHexGridData": 2, "InitializeHexGridData": 2,
                                    "::HeapAllocator(": 2, "::MarkData()": 0 if cell == "CachedPlotData" else 2})
            require("cmp DWORD PTR [rbx+0x20],eax" in body and any(i.startswith("jge ") for i in body),
                    "signed capacity branch")
        elif op == "DynamicHexGrid.destroy":
            calls(native, address, {"ReleaseHexGridData": 1, "::HeapAllocator(": 1})
            require("cmp QWORD PTR [rbx+0x10],0x0" in body, "null storage guard")
        elif op == "HexGrid.allocate":
            calls(native, address, {"::LocalAlloc(": 1, "InitializeHexGridData": 1})
            require(("mov edx,0x4" if cell == "CachedPlotData" else "mov edx,0x1") in body,
                    "incorrect alignment")
    for ctor, dtor in [("0x2d064e0", "0x2d07140"), ("0x2d1bfc0", "0x2d1cca0")]:
        calls(native, ctor, {"::DynamicHexGrid()": 3, "::Resize(TFGXInt2": 3, "::SetWrapX(": 3})
        calls(native, dtor, {"::~DynamicHexGrid()": 3})
    calls(native, "0x2d1abc0", {"::DynamicHexGrid()": 1, "::Resize(TFGXInt2": 1,
                                "::SetWrapX(": 1, "::~DynamicHexGrid()": 2})
    relocations = objdump(native.image, "-R")
    for slot, name in [(0x3ad5338, "__cxa_pure_virtual"), (0x3ad5340, "__cxa_pure_virtual"),
                       (0x3af3a90, "8AllocateEmm"), (0x3af3a98, "4FreeEPv")]:
        require(re.search(rf"^{slot:016x} .*{name}", relocations, re.M), f"wrong vtable slot {slot:x}")
    calls(native, "0x2d07510", {"Platform::MallocAligned(": 1})
    calls(native, "0x2d07530", {"Platform::FreeAligned(": 1})


def compiled():
    # Use the real policy and an int cell to isolate the four-byte storage path.
    probes = compile_probe(r"""
#include "Hex/DynamicHexGrid.hpp"
using Grid = Hex::DynamicHexGrid<Hex::HexGridData<int>>;
static_assert(sizeof(Grid) == 40);
extern "C" void construct(Grid* p) { new (p) Grid; }
extern "C" void destroy(Grid* p) { p->~Grid(); }
extern "C" void caller(FGXInt2 dims, void (*observe)(Grid&)) {
    Grid grid;
    grid.Resize(dims);
    observe(grid);
}
""", ROOT / "include")
    for name, targets in {"construct": ["SquareGridPolicyX_OptionalWrapX", "HeapAllocator"],
                          "destroy": ["FreeAligned"], "caller": ["MallocAligned", "FreeAligned"]}.items():
        listing = " ".join(op for _, op in probes[name])
        for target in targets:
            require(target in listing, f"{name}: missing compiled reference to {target}")


if __name__ == "__main__":
    verify(Native())
    compiled()
    print("Verified 42 XP2 grid entries, splitter and cache callers, allocator slots and compiled lifetime probes.")
