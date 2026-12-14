# GameEffects allocator

[Allocator<T>](../../../include/GameEffects/Memory/Allocator.hpp) represents
2,372 one-byte DWARF specializations in GameEffects_Memory.h. The
[addresses](addresses.tsv) and [archetypes](archetypes.tsv) link every
original address to a template marker. Run the following from the checkout.

```sh
python3 tools/special_members.py --scan
python3 tools/special_members_test.py
python3 tools/allocator_assembly.py
python3 tools/stitch_audit.py
cargo nextest run --locked game_effects_allocator
```

The scan lists return-only candidates across the original inventory,
including entries already implemented. It authorizes no edits. The allocator
verification needs the pinned XP2 image, the primary checkout's GNU objdump
cache and an x86-64 Linux C++20 compiler (tested with GCC). It also runs as
an ignored native check. Use `--write` on the allocator verifier to regenerate
the indexes and function records after checking any evidence changes.

## What the gate verifies

* All 5,930 constructor and destructor bodies have a single-byte `ret`.
  Each original ELF entry must match one unambiguous C2 or D2 symbol.
  Default, copy, conversion and destruction have separate groups.
  For example, 0x2456fb0 constructs a rebound allocator at 0x2457140,
  allocates through 0x2457150, and copies the original allocator twice.
  The temporary and the embedded copy have independent lifetimes.
* Compile a representative specialization, require both base and complete
  ABI entries and inspect the optimized placement, copy, move, conversion,
  destruction, by-value call and return probes. Only an entry `endbr64` may
  precede the return. The caller check compares the complete instruction
  bytes and relocation targets to an independently compiled empty-body
  reference with the original nontrivial declarations. Omitting copy and
  destruction changes by-value passing even though both operations do
  nothing. Out-of-class default definitions retain that convention.
* Decode all 1,193 byte multipliers and verify the complete allocation and
  deallocation instruction streams, diagnostic literal, PLT targets and
  jump-slot relocations. Compile and compare a call for each of the 47
  observed element widths with the corresponding decoded platform call.
  The [standalone host](../../../src/GameEffects/Memory/Allocator.cpp) uses
  the system heap, ignores diagnostic metadata and throws on allocation
  failure. XP2 platform heap failure behavior is outside this module.
* The remaining 35 element constructions and 13 destructions have distinct
  instruction fingerprints where the compiler inlined library operations.
  The [direct test](../../../tests/GameEffects/Memory/Allocator.cpp) exercises
  C++ forwarding, ownership transfer, cleanup, subscription lifetime and
  argument copies. The local standard library supplies its own string,
  tuple, container and reference-counting internals.

The comparison applies to these operation groups. It does not imply that
the complete calling game functions, C++ library layouts or allocator
failure paths are binary-identical. Unknown lifetime bodies, missing entry
points, changed callers or unresolved imports fail verification. Leave such
cases pending with their original assembly until separately established.
