# Definition catalog exports

`GameCore::Exports::Definitions` implements 37 sets of five virtual methods.
The first interface covers 36 catalogs. The second exposes unit abilities.
Both also have a feature interface query which always returns null. The
object has no catalog state. Every catalog method checks the repository
in the active context and calls the corresponding global getter. As in
XP2, a context must already be bound. A missing repository yields zero
counts, all-ones hashes and indices, and null strings.

The export templates share the hash and string behavior of
[GameCore::Types](../types/README.md).
Goody huts and notifications return the type name. Gossip, moments and
continents use the description. The remaining 32 use the name.
Index lookup for hashes walks the primary collection in order and
returns the first matching position. Duplicate hashes can therefore
select different rows for the index and text queries.

`python3 -B tools/export_assembly.py` verifies the two vtables using the
pinned ELF relocations, the DWARF base offsets and the secondary thunks.

## Export ownership

The two Definitions interfaces share one allocation. Release once through either view, including
the secondary pointer at offset eight. The other 48 exports covered by
[the lifetime records](../../functions/export_lifetimes.tsv) start with
one reference. Every successful query adds one, including queries for
ICvUnknown. A count of one on entry to DecrementReference causes deletion
without first writing zero. Only Unit uses a virtual deleting destructor.
The context factories for Calendar and DiplomacyManager return fresh
counted objects.

A C++ delete expression on a nonvirtual base would
end the object's lifetime before that dispatch. The external Platform
heap uses host malloc and free. GUIDs use the 16-byte layout of DWARF
`Types::guid_t` (DIE 0x006cdf06).

Run `python3 -B tools/export_lifetimes.py` to check DWARF
sizes and compare Clang 18 and XP2 vtable relocation offsets, ownership
symbols and method names. Clang emits a trap for the unreachable abstract
deleting entries, whereas GCC emits a body. The table check
does not establish their argument ABI or behavior.

GameClimateManager
omits count initialization.
