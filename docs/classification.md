# Whole-image XP2 address accounting

For current counts, run `python3 -B tools/stitch_audit.py` with the
[offline evidence](stitching.md#audit-and-checks).
It verifies the pinned graph symbol table and writes
`target/graph/classification.tsv`. Each distinct ELF function start gets
one row with its status, reason, location and all symbol aliases. A location
points to working C++ or, if unplaced, the corresponding line in
`target/graph/symbols.tsv`. A closure with a verified parent points to
the parent's C++ and gives its RVA.

## Historical snapshot

The table records an earlier revision. Run the audit above for your checkout.

| Status | Distinct RVAs | Basis |
| --- | ---: | --- |
| implemented | 20,556 | Function record and matching C++ provenance |
| pending | 68,058 | 63,373 tagged C++ addresses, 2,522 unmapped bodies and 2,163 unresolved closures |
| library code | 87,139 | Standard library, EASTL, other libraries and generic engine helpers |
| out-of-scope | 2,689 | 1,863 startup and cleanup helpers, 243 ABI thunks, 279 closures assigned to parents and 304 strategy, editor or output functions |
| Total | 178,442 | Pinned Linux XP2 image |

## Reading the audit

[The rules](../tools/classification.py) give existing records and pending
C++ sites priority. Partial records count as pending. This is an address
inventory, independent of scenario reachability. Pending includes scaffolds
in areas outside the simulation goal. A pending test marker provides no
behavioral coverage. The implementation count reflects the records and
does not independently verify test quality or native equivalence.

Library rules inspect the defining family, including engine containers,
allocators and archive templates. Game logic that merely uses a library
type stays eligible. Conflicting alias classifications and unknown bodies
stay pending. Review unplaced entries by filtering pending rows with
locations starting with `target/graph/`. Treat exclusions for compiler
helpers as applying to the standalone entry only. Preserve observable
initialization, pointer adjustments and closure behavior in the relevant
owners. The [graph](graph.md) describes scenario-specific exclusions separately.
