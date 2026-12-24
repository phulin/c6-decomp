# Reconstructing XP2 functions

Use the [library setup](../tools/reconstruction/README.md) for generated
declarations and the [comparison guide](../tools/reconstruction/matching.md)
for instruction and relocation checks.

## Find a function

Look up the address in [data/ports.tsv](../data/ports.tsv) or search
`src/` for its XP2 marker. [Template families](templates/) can share a
definition across many addresses. Inspect the [graph](graph.md) for
callers and the original image for the implementation.

~~~sh
python3 -B tools/xp2.py 0x2b32260
python3 -B tools/reconstruction/match.py --file src/GameCore/Player/Instance.cpp
~~~

## Audit and checks

Use DWARF for ownership, field types, inheritance and overloads. Check
the order of calls, field writes, numeric conversions, branches and RNG
draws against the original instructions. Mark definitions with
`// Linux XP2 RVA 0x...`. The [function records](functions/) provide
additional context.

Run the affected [C++ tests](../tests/) in the incremental Debug build.
Use the separate machine-code comparison to verify each affected file.

## Host code

libGameCore_XP2.so imports about 420 functions from the Linux Civ6
executable (`../c6-assets-linux/Civ6`, SHA-256
`106d4986567cf60aad787dfac990d089e41775e04b5f40e073f59a3a8ffe74f4`). Among them
are typed variants, CRC, jobs, strings and the Lua VM. The executable is
`ET_EXEC` at base `0x400000`, so its addresses are virtual addresses, not
RVAs. Host function definitions have their own address markers.

- Put `// Linux Civ6 VA 0x...` immediately above it. The tag line holds only
  addresses, separated by `and`, commas or `->` for tail calls. Put any
  description on the lines below it.
- Tag only function entries that have a dynamic symbol in the executable. The
  executable is stripped, so cite local functions and mid-function addresses
  in prose as `Civ6 VA 0x...`.

`python3 -B tools/host_audit.py` checks the executable's hash, resolves each
tagged address to its symbol and writes `target/graph/host.tsv`.

The executable statically links SQLite 3.18.0. Queries without `ORDER BY`
can return rows in an order chosen by that version's query planner.
