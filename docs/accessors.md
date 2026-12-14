# Linux XP2 scalar accessor prototype

Generate the [graph tables](graph.md) first. Run from the repository root
with Python 3.11+, c++, llvm-config-18 and the LLVM 18 development libraries.

```sh
python3 tools/accessor_test.py
python3 tools/accessors.py
```

The second command verifies the pinned image hash, extracts DWARF evidence,
scans the graph, compiles the demonstration as C++20 and runs its direct
tests. All generated evidence stays in `target/accessors/`. The simulator,
function index and graph files are untouched. No original engine runs.

* `candidates.tsv` lists distinct typed matches before field mapping. Filter
  by status and reach. The graph supplies role and walk for absent addresses.
* `accessors.cpp` contains isolated logical owners, methods and tests for
  the requested, mapped subset. Tests read or write the field independently
  of the paired method and check other generated fields on the same owner.
* `review.md` lists rejected requests, reasons and outgoing call or jump
  sites. Inspect the native control flow before deciding execution order.
* `partial.tsv` is a review template. Every row stays partial, including
  successful examples. No generated test establishes native agreement.

To try other addresses, copy [the bindings](../tools/accessor_fields.tsv)
under `target/` and map each verified owner, member, decimal offset and
scalar to a logical owner and field. Choose valid C++ identifiers. Use
explicit hexadecimal RVAs to replace the demonstration selection.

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
booleans. Get, Is and Has methods must be const with no arguments. Set
methods take one matching scalar and return void. References, pointers,
bitfields, conversions between types and additional operations are outside
this prototype. Native offsets never enter the generated C++.

At graph commit `daba8ee`, 1,009 addresses matched. Of these, 426 already
had implementation records and 583 were absent. The latter include 37
reachable only by adding record roots. Of the remaining 546 (540 reads,
6 writes), 358 have graph role definition and 177 catalog-id. Review scope
before adding bindings. The scan includes shared code and some presentation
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
and graph evidence, GNU objdump and Clang 18. This checks the
[2,134 methods](functions/definition_accessors.tsv) on 299 definition rows
independently of the prototype selection. The 1,663 setters and 471 getters
include signed and unsigned values, packed flags, floats, optional scalars,
borrowed definition pointers and collections of borrowed pointers.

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

The `definition_accessors` C++ check exercises 1,877 addresses with boundary
values, absent and present optionals, replacement and null pointers, and
collection identity and move checks. The other 257 had no public way to
initialize or observe the private field in isolation at recovery time.
Their records identify the compiled checks. These checks use offline
evidence and do not run the original engine.

## Gameplay cache reads

Run `python3 tools/cache_accessors.py` with the same XP2 evidence, configured
EASTL headers and Clang 18. The [251 accessors](functions/cache_accessors.tsv)
read cached unit, city, game, map and player state. The checker walks named
DWARF fields through nested Values and reflection records. It checks a unique
ELF symbol, linkage and the entire native load, bit extraction or subobject
address calculation. The C++ test probes check the member pointer type,
including constness, and compare each compiled method with an independent
access to the identified field in the local layout. The seven virtual map
methods are checked at their entry points. Dispatch remains separate.

The [eight constructors](functions/cache_construction.tsv) have separate
checks for native calls, constructor aliases and compiled stores. The
`cache_accessors` executable constructs growth, culture and rock band caches
and exercises 41 reads. City constructors clear Q8 values through the
default constructor at 0x1fceb60. The tests supply distinct integers before
reading the remaining fields. These checks use local objects. No native
game ran. Other cache lifetimes, synchronization and population remain
pending. Layouts are logical, with unpacked flag fields and existing
placeholder types outside the verified paths. No binary interchange is
assumed. Reference getters through stored pointers require live pointees.

## Production member functions

[Leaf records](functions/leaf_methods.tsv) select existing single-RVA methods.
Run `python3 -B tools/leaf_methods.py` with the pinned class and GNU assembly
indexes and configured EASTL flags. The tool regenerates each definition in
memory, checks the tagged source and compares Clang 18 output to the complete
XP2 listing. Run `python3 -B tools/test_leaf_methods.py` for rejection cases.

To extend the batch, review the runtime caller and owner first, then pass
`--add` followed by pending method RVAs. On the pre-batch tree the same command
accepts the first column of the records, excluding the header. Unsupported shapes
stay pending. Ambiguous symbols, stale scaffolds and compiler mismatches abort
before writing. Refresh both audits and the runtime worklist after generation.

A direct load or store must match one DWARF field on the receiver, its type,
registers and width. The emitted displacement must select that named field
in the local class. Boolean loads may zero-extend into EAX since only AL carries
the result. Empty methods and constants permit no memory access. In particular
the metadata queries leave their output arguments alone and the quest hooks
do no cancellation work themselves. These checks cover method bodies only.
They do not establish virtual dispatch, object layout parity or a live engine
comparison. The production modifiers check also calls both unit-copy metadata
overloads and checks a sentinel string.
