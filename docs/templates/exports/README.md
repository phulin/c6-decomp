# Definition catalog exports

`GameCore::Exports::Definitions` implements 37 sets of five virtual methods.
The first interface covers 36 catalogs. The second exposes unit abilities.
Both also have a feature interface query which always returns null. The
object has no catalog state. Every catalog method checks the repository
in the active context and calls the corresponding global getter. As in
XP2, a context must already be bound. A missing repository yields zero
counts, all-ones hashes and indices, and null strings.

The export templates share the hash and string behavior of
[GameCore::Types](../types/README.md). Display text is a borrowed key.
Goody huts and notifications return the type name. Gossip, moments and
continents use the description. The remaining 32 use the name.
Index lookup for hashes walks the primary collection in order and
returns the first matching position. Duplicate hashes can therefore
select different rows for the index and text queries.

`python3 -B tools/export_assembly.py` verifies the two vtables using the
pinned ELF relocations, the DWARF base offsets and the secondary thunks.
The regular inline assembly audit also checks the normalized instructions,
enum widths, signatures, repository getter, row methods and C++ bindings.
The 146 template instances include four entries omitted from the original
namespace scaffold. Use `--write` to regenerate the two digest indexes
after reviewing the listings.

`check_definition_exports` exercises both interfaces on an allocation returned
by `Context::GetDefinitions` before, during and after repository ownership.
Pass the stock gameplay SQLite database to check all exported rows by
index and hash. These tests do not run the native engine.

## Export ownership

The two Definitions interfaces share one allocation. Querying either
interface borrows a view. Release once through either view, including
the secondary pointer at offset eight. The other 48 exports covered by
[the lifetime records](../../functions/export_lifetimes.tsv) start with
one reference. Every successful query adds one, including queries for
ICvUnknown. A count of one on entry to DecrementReference causes deletion
without first writing zero. Only Unit uses a virtual deleting destructor.
The context factories for Calendar and DiplomacyManager return fresh
counted objects. The context itself remains the simulator message owner.

Call `ICvUnknown::operator delete(view)` directly on a live interface
to dispatch Destroy. A C++ delete expression on a nonvirtual base would
end the object's lifetime before that dispatch. The external Platform
heap uses host malloc and free. GUIDs use the 16-byte layout of DWARF
`Types::guid_t` (DIE 0x006cdf06). CityCulture and CityGrowth have the
same ID in this build.

`check_export_lifetimes` exercises the ID constants, pointer fields,
cross-interface queries and reference transitions. The two pointer
constructors select either live or cached state without dereferencing
or owning it. Run `python3 -B tools/export_lifetimes.py` to check DWARF
sizes and compare Clang 18 and XP2 vtable relocation offsets, ownership
symbols and method names. The check also verifies the Unit destructor
pair and final caller. Clang emits a trap for the unreachable abstract
deleting entries, whereas GCC emits a body. Pending method signatures
retain some simulator types and opaque parameters. The table check
does not establish their argument ABI or behavior.

Game and Player acquire engine locks for live objects. GameClimateManager
omits count initialization. These variants remain pending, as do exports
with other untested ownership or payload layouts.
