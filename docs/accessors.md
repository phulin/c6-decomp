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
