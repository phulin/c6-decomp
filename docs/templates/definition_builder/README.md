# Definition collection loading

XP2 DWARF places the borrowed connection in DefinitionCollectionBuilder at
offset zero in Definition_Infrastructure.h. The constructor at 0x224a090
stores it. The two member templates use the same 324 pairs of concrete
builder and collection types.

Run `python3 -B tools/definition_builder_assembly.py` to compare the
[map](addresses.tsv) and [digests](archetypes.tsv). For each DWARF method
the script checks its ELF signature and the exact row and collection callees.
It verifies that both inlined SQL addresses agree with the corresponding
concrete getters before substituting their names. The digest retains the data
addresses, indirect slots, local control flow and cleanup.

* BuildCollection has one sequence (0x224a0a0). Both queries prepare even
  when the first fails. Both must succeed before either steps. The count is
  zero if the first step fails. Reset precedes reserve. Each new definition
  receives the current size before append. Rows reset once after iteration.
  The owning query handles release in reverse order.
* ResolveProperties has 152 short bodies (0x2260d20) and 172 with an unwind
  landing pad (0x2260e00). Both use the same TypeProperties text at 0x2e540a3
  and call each row in primary order even if prepare returned null. The row
  handles stepping and reset. C++ supplies query cleanup.
* For the district adjacency loader (0x224fe00), the count and row SQL
  reside at 0x2e39bcc and 0x2e39bf6. The pinned Linux host Query vtable
  entry at 0x53b3440 + 0xe8 names GetText(int) at 0x395d7f4. The two
  reference queries at 0x2e4ae77 and 0x2e4a1f1 join rows by yield change ID
  and district type. The row's own property method at 0x231ba60 just returns.

[Tests](../../../tests/GameCore/Definition/property_builders.cpp) exercise
both templates, scalar and collection reference assignment on in-memory
SQLite data, plus a synthetic indexed row for query failures, ordering and
unwinding. The C++ rows use standard strings and smart pointers, including
cleanup of uncommitted rows on exception. The tests do not run XP2, execute
every specialization, or implement the remaining row builders and property
consumers.

## SQL getters

The 648 concrete getter methods each return an XP2 data literal. The paired
addresses were checked against the inlined loads above. Two addresses appear
in [the district records](../../functions/definition_builder.tsv), with the
remaining 646 in [the SQL records](../../functions/builder_sql.tsv).
[The SQL test](../../../tests/GameCore/Definition/builder_sql.cpp) calls every
pair and checks FNV-1a on both strings including their NUL terminators against
the bytes from the pinned image. It constructs empty SQLite tables using the
returned column lists and checks counts and row order with two synthetic
rows per table. This checks query text and execution independently of the
pending row decoders. It does not validate a real rules database schema.
