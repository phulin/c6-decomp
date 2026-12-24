# Definition collection loading

XP2 DWARF places the borrowed connection in DefinitionCollectionBuilder at
offset zero in Definition_Infrastructure.h. The constructor at 0x224a090
stores it. The two member templates use the same 324 pairs of concrete
builder and collection types.

For each DWARF method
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
  handles stepping and reset.
* For the district adjacency loader (0x224fe00), the count and row SQL
  reside at 0x2e39bcc and 0x2e39bf6. The pinned Linux host Query vtable
  entry at 0x53b3440 + 0xe8 names GetText(int) at 0x395d7f4. The two
  reference queries at 0x2e4ae77 and 0x2e4a1f1 join rows by yield change ID
  and district type. The row's own property method at 0x231ba60 just returns.

## SQL getters

The 648 concrete getter methods each return an XP2 data literal. The paired
addresses were checked against the inlined loads above. Two addresses appear
in [the district records](../../functions/definition_builder.tsv), with the
remaining 646 in [the SQL records](../../functions/builder_sql.tsv).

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

The pinned Linux host Database::Query address point is 0x53b3440.

| Slot | Method | Target |
| --- | --- | --- |
| 0xd0 | ColumnType(int) | 0x395d778 |
| 0xe8 | GetText(int) | 0x395d7f4 |
| 0xf0 | GetBool(int) | 0x395d870 |
| 0xf8 | GetInt(int) | 0x395d90e |
| 0x118 | GetFloat(int) | 0x395d9d4 |

The check pairs DWARF owners and allocation sizes with the builder
listings, matches SQL columns to query slots, indices, null branches and
setter targets, and compares the C++ operations in order. For text
accessors it maps native displacements to DWARF fields and checks the
optional and hash paths. Construction and destruction use
C++ member lifetimes, including for rows with pending lifecycle listings.

Fields without public read access
rely on the assembly check for their assignment. The two
Route_XP2 getters at 0x2bceae0 and 0x2dc5d40 read the expansion row.

## Repository and lookup path

The constructor (0x220a250) visits members in declaration order.
The destructor (0x220b180) reverses that order. Each collection releases its
rows in insertion order.

Repeated calls append rows. Six source files group
the template instantiations to limit compiler memory. The row and property
representations retain the limitations in [property assignments](../../property_assignments.md).

Run `python3 -B tools/definition_repository.py` to check DWARF field types
and offsets, both complete lifetime listings, the 648 member and namespace
getters, context lookup and AI city site access order.
