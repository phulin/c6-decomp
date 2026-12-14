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

`check_definition_exports` exercises both interfaces on a stack instance
before, during and after repository ownership. Pass the path to the
stock gameplay SQLite database to additionally check all exported rows
by index and hash against repository getters. These tests do not run
the native engine. The interface factory, allocator, QueryInterface and
Destroy remain pending.
