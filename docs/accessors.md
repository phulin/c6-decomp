# Linux XP2 scalar accessor prototype

Generate the [graph tables](graph.md) first.

```sh
python3 tools/accessor_test.py
python3 tools/accessors.py
```

All generated evidence stays in `target/accessors/`.

* `candidates.tsv` lists distinct typed matches before field mapping. Filter
  by status and reach.
* `review.md` lists rejected requests, reasons and outgoing call or jump
  sites. Inspect the native control flow before deciding execution order.
* `partial.tsv` is a review template. Every row stays partial, including
  successful examples. No generated test establishes native agreement.

```sh
python3 tools/accessors.py --fields tools/accessor_fields.tsv 0x20a0e60 0x22286c0 0x2a67120
```

## Acceptance rules and evidence

The scanner skips excluded and outside entries and rejects aliases and
outgoing edges. It decodes the entire symbol as a single load into EAX
or AL, or store from ESI or SIL, followed by a plain return. The only
address form is RDI plus a nonnegative constant. DWARF must agree on
the method extent, owner, signature and unique direct member at that
offset. Typedefs resolve to signed or unsigned 32-bit integers or one-byte
booleans. Get, Is and Has methods must be const with no arguments. Native offsets never enter the generated C++.

At graph commit `daba8ee`, 1,009 addresses matched. Of the remaining 546 (540 reads,
6 writes), 358 have graph role definition and 177 catalog-id. The scan includes shared code and some presentation
helpers, and a match can duplicate behavior already expressed inline.

The default run tests 12 methods. Four were absent from that index.

| RVA | Logical method | Reach |
|---|---|---|
| 0x1fccc60 | Building::GetCollectionIndex | direct |
| 0x20a0e60 | Civic::GetCost | direct |
| 0x22286c0 | Civic::SetCost | record-only |
| 0x2d073c0 | GridPolicy::SetWrapX | direct |

The other eight exercise already indexed Congress, deal and start region
pairs. For example, the Congress completed turn getter and setter resolve
to the same signed field at offset 724 even though the member name differs
from the methods. The demonstration rejects ChangeWantsCongressToMeet
(0x2a67120) and lists three direct calls for manual review.

## Definition row methods

Run `python3 tools/definition_accessors.py` with the pinned image, class
and graph evidence, GNU objdump and Clang 18.

Each method needs a unique ELF symbol matching its DWARF linkage, a complete
instruction match and one direct member of the right type. Flag checks
translate DWARF's high-end bit numbering and check the shift, mask and
read-modify-write width. Optional and collection routines must call the
corresponding typed copy or move operation, or return the collection by
reference. The checker also compiles each C++ call with a signature assertion
and compares the emitted instructions to Clang's record layout for that
named member. Linux XP2 offsets are evidence only. The C++ rows retain
logical bool fields, standard optionals and vector storage, so instruction
bytes, absolute offsets and object representations can differ.

## Gameplay cache reads

Run `python3 tools/cache_accessors.py` with the same XP2 evidence, configured
EASTL headers and Clang 18. The [251 accessors](functions/cache_accessors.tsv)
read cached unit, city, game, map and player state. The checker walks named
DWARF fields through nested Values and reflection records. It checks a unique
ELF symbol, linkage and the entire native load, bit extraction or subobject
address calculation. The seven virtual map
methods are checked at their entry points. Dispatch remains separate.

The
`cache_accessors` executable constructs growth, culture and rock band caches
and exercises 41 reads. City constructors clear Q8 values through the
default constructor at 0x1fceb60. No binary interchange is
assumed. Reference getters through stored pointers require live pointees.

## Production member functions

[Leaf records](functions/leaf_methods.tsv) select existing single-RVA methods.
Run `python3 -B tools/leaf_methods.py` with the pinned class and GNU assembly
indexes and configured EASTL flags. The tool regenerates each definition in
memory, checks the tagged source and compares Clang 18 output to the complete
XP2 listing.

On the pre-batch tree the same command
accepts the first column of the records, excluding the header. Ambiguous symbols, stale scaffolds and compiler mismatches abort
before writing. Refresh both audits and the runtime worklist after generation.

A direct load or store must match one DWARF field on the receiver, its type,
registers and width. The emitted displacement must select that named field
in the local class. Boolean loads may zero-extend into EAX since only AL carries
the result. Empty methods and constants permit no memory access. The production modifiers check also calls both unit-copy metadata
overloads and checks a sentinel string.
