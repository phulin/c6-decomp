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

[Tests](../../../tests/GameCore/Definition/PropertyBuilders.cpp) exercise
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
[The SQL test](../../../tests/GameCore/Definition/BuilderSQL.cpp) calls every
pair and checks FNV-1a on both strings including their NUL terminators against
the bytes from the pinned image. It constructs empty SQLite tables using the
returned column lists and checks counts and row order with two synthetic
rows per table. This checks query text and execution independently of the
pending row decoders. It does not validate a real rules database schema.

## Definition rows

[The row records](../../functions/builder_rows.tsv) cover 293 additional
BuildDefinition methods, 851 text setters and 233 text getters. These rows
use the existing typed definition classes. The builders read 1,799 columns
including row IDs. The 346 nullable reads first call ColumnType and skip the
value read for type 5. A present empty string remains distinct from NULL
in an optional field. The 300 setters with a cached hash call
`MakeHash(const char*)` at `0x2d577c0` for every non-null input, including
the empty string, and clear the hash on null input. The direct call graph
links all 300 to this overload. The UTF-16 and wide overloads at
`0x2d577e0` and `0x2d57800` have no direct callers in the pinned image.

The pinned Linux host Database::Query address point is 0x53b3440. The
following slots are visible in the host's .data.rel.ro section and the
targets in its dynamic symbols.

| Slot | Method | Target |
| --- | --- | --- |
| 0xd0 | ColumnType(int) | 0x395d778 |
| 0xe8 | GetText(int) | 0x395d7f4 |
| 0xf0 | GetBool(int) | 0x395d870 |
| 0xf8 | GetInt(int) | 0x395d90e |
| 0x118 | GetFloat(int) | 0x395d9d4 |

Run `python3 -B tools/definition_rows.py` with the pinned class evidence.
The check pairs DWARF owners and allocation sizes with the builder
listings, matches SQL columns to query slots, indices, null branches and
setter targets, and compares the C++ operations in order. For text
accessors it maps native displacements to DWARF fields and checks the
optional and hash paths. The simulator uses standard strings and optionals
and cleans up row storage on exceptions. Construction and destruction use
C++ member lifetimes, including for rows with pending lifecycle listings.

[The row tests](../../../tests/GameCore/Definition/BuilderRows.cpp) run the
293 SQL queries on synthetic SQLite tables with three rows each. They check
call order, value types, null branches, accessible fields and getters, and
directly clear the text fields again. Fields without public read access
rely on the assembly check for their assignment. Boolean test data uses
integers and NULL. Host conversions from other types, property resolution,
the full rules database and native execution are outside these tests.
[The simulator row records](../../functions/simulator_rows.tsv) add 22
builders reading 295 columns into shared simulator classes, 285 setters
and 39 getters. The same decoder check covers their allocation sizes and
ordered SQL reads. SQLite tests inspect all columns and run each through
BuildCollection with the native choice of hash index. Resource, feature
and terrain rows retain separate display names and type keys. The two
Route_XP2 getters at 0x2bceae0 and 0x2dc5d40 read the expansion row.
Simulator route callers borrow that row through an explicit binding.
An absent binding keeps the previous default of no unit restriction
and zero charges. The tests use synthetic data and do not establish
native layout, constructor defaults for unresolved references or automatic
binding of expansion rows.

## Repository and lookup path

[Repository](../../../include/GameCore/Definition/Repository.hpp) owns 324 typed
collections. The constructor (0x220a250) visits members in declaration order.
The destructor (0x220b180) reverses that order. Each collection releases its
rows in insertion order. The fields occupy 0x2e80 bytes on the tested Linux
build. The context owns the repository through a unique pointer at native
offset 0x30. The host binds the current context and supplies its repository
before calling namespace getters. Context startup and shutdown still have
pending work outside this path.

[Initialize](../../../src/GameCore/Definition/Repository/Initialize.cpp)
uses a single borrowed connection. It builds every collection, resolves
527 relationships against the loaded collections, then loads properties
for every collection. Repeated calls append rows. Six source files group
the template instantiations to limit compiler memory. The row and property
representations retain the limitations in [property assignments](../../property_assignments.md).

Run `python3 -B tools/definition_repository.py` to check DWARF field types
and offsets, both complete lifetime listings, the 648 member and namespace
getters, context lookup and AI city site access order. The check tracks
register and stack values through Initialize and matches all 1,176 calls,
including the builder constructor. It checks the forwarded template
target of each relationship function.

[Repository tests](../../../tests/GameCore/Definition/Repository.cpp)
exercise context switches, release on replacement, primary and hash order,
SQLite links, absent tables, properties and repeated initialization.
[Link tests](../../../tests/GameCore/Definition/Functions.cpp) call each
forwarder with a connection that checks SQL and returns no query. These
synthetic cases do not establish complete stock database equivalence.
