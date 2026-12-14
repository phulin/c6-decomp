# Definition property resolution

XP2 DWARF places the two public static member templates in
`Definition_Infrastructure.h` at lines 416 and 447. The concrete builders
publicly inherit their corresponding template at offset zero. The 126 named
reference collection aliases used by the assignment methods resolve to
`DefinitionReferenceCollection<T>` in the ELF signatures.

Run `python3 -B tools/property_assembly.py` to check the [address map](addresses.tsv)
and [digests](archetypes.tsv). The script matches the DWARF owners, template
parameters and ELF signatures. It substitutes only the expected builder, row
and container calls for each instantiation. Local branch targets become
instruction indices. Indirect slots, registers, immediate values and unwind
paths remain in the comparison. Each family has one normalized instruction
sequence. Inspect them with `python3 tools/xp2.py 0x221fcb0 0x2220860 0x2082db0`.

Both paths prepare once, bind each signed database ID to parameter 1 and
reset after each base row. Bind and reset return values are ignored. The 326
scalar methods step once and preserve the old value if the row or its target
is absent. The 201 collection methods consume all results, skip unresolved
IDs, keep duplicates in query order and assign even an empty collection.
Exceptions release the query without an extra reset.

## Database interface evidence

The pinned Linux host executable exports the concrete database symbols.
GNU objdump shows the first virtual entries at 0x53b30a0 for Connection and
0x53b3440 for Query. Offsets below are relative to those entries.

| Owner | Offset | Method | Host RVA |
|---|---|---|---|
| Connection | 0x18 | Query(const char*, int) | 0x395b42e |
| Query | 0x08 | Destroy() | 0x395d28a |
| Query | 0x20 | Step() | 0x395d3f0 |
| Query | 0x38 | Reset() | 0x395d49a |
| Query | 0x68 | Bind(int, int) | 0x395d572 |
| Query | 0xf8 | GetInt(int) | 0x395d90e |

The C++ interfaces expose only these operations. Their vtables have no ABI
compatibility guarantee. C++20 destroying delete lets XP2's null check and
virtual Destroy call run while the object is live.

[Tests](../../../tests/GameCore/Definition/property_builders.cpp) execute
the district adjacency and first agenda exclusion queries from XP2 data
addresses 0x2e43be7 and 0x2e44247 against synthetic in-memory SQLite tables.
They exercise real row lookup, assignment, query failure and exceptional
cleanup. Other builders' SQL, assignments and row methods retain their own
pending listings. The comparison covers original instantiations, without
comparing compiler output or running the original engine.
