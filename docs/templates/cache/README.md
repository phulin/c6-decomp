# Event stream block storage

Run `python3 -B tools/cache_assembly.py` to verify the 1,333 template RVAs in
[the index](addresses.tsv). The tool checks the XP2 image and GNU objdump
digest, DWARF method and class tables, demangled symbols, block arguments and
node sizes. It emits the 36 normalized variants of 27 operations under
`target/templates/cache`. Local labels replace branch addresses. Node link and
flag offsets are relative to the DWARF size. Direct calls keep their overloads.
The six bare-return constructors must also pass emitted base and complete
entry and placement construction caller comparisons.

The 58 payloads use 16 slots per block except GameEras with two. Their
`entry_size` immediates equal the DWARF node sizes. The block budget excludes
the allocator's extra eight bytes. See 0x2707230, 0x27072c0, 0x27073a0,
0x2707df0 and 0x2707eb0 for allocation order, link reuse and reverse clear.
The initial 32,768-byte reserve comes from .data at 0x3bffcec. FreeNode
checks validity before freeing and checks the reserve only on transition to
empty. A positive limit at 0x2707c40 only queries capacity. A zero limit
releases the blocks and resets both key and high-water mark.

The [focused test](../../../tests/GameCore/Cache/Containers.cpp) uses real
inline payloads and a lifetime-counting payload. Host allocations keep free
pointers outside inactive objects. Explicit clear destroys live slots newest
block first. As in XP2, normal teardown releases the index and owned raw
blocks without invoking outstanding payload destructors. Callers should
use explicit clear when payload destruction matters. Native block sizes govern
accounting even when pending payload members have smaller host layouts.
Opaque reflected fields of inline records retain their DWARF byte spans.
Nontrivial entry constructors, moves and destructors still call their own
pending methods. No event manager delivery or live native execution was tested.

## Generated declaration build

The [native cache templates](../../../native/src/GameCore/Cache) cover the 27
operations in the index. The generated classes supply the implicit node move
and the two implicit destructors. The remaining 24 operations have explicit
definitions. The keyed container uses the generated EASTL vector map and
[block allocator](../../../native/src/Types/CustomIterableBlockAllocator.inl).
The allocator definitions cite representative RVAs from the AiGrandStrategic
and District specializations. Their callees are outside the 1,333 cache RVAs.

The [native test](../../../native/tests/GameCore/Cache/Templates.cpp) checks
the generated PlotEntry copy, ReactorEntry reserve transitions, GameEras
entry size and tracked payload lifetime, including free-list reconstruction
across two retained blocks. It does not instantiate all 58 payloads or run
the original engine. As in the XP2 assembly, the allocator accesses intrusive
links and deletion flags in raw slots before placement construction and after
destruction. This relies on storage behavior outside portable C++17 object
lifetime guarantees. The move checks supply initialized metadata. Moving
temporary nodes with indeterminate metadata remains unverified.
