# Sparse plot rows

XP2_Map_Sparse_Plot_Vector.h line 23 gives both DWARF instantiations the
same three members and interface, including queries with no standalone
yield-list RVA. The [24 listings](addresses.tsv) form [18 groups](archetypes.tsv)
after substituting the row type and normalizing relocations and local
branches. Groups 1 and 2 retain distinct row constructor, destructor and
stream calls for the yield list and EASTL vector respectively.

Construction initializes the two vectors then the empty row. Destruction
reverses the order. Both assignments operate in declaration order. Native
call sites include 0x2dd88fc and 0x2dd89fc for construction, 0x2dd8c4a
and 0x2dd8b2a for destruction, 0x2ddb43a and 0x2ddf57a for moves, and
0x2de1f05 and 0x2de27a5 for copies. Ten GCC -O3 caller comparisons using
tools/special_members.py matched the implicit operations against in-class
defaults, including placement construction with and without parentheses.
The two outer vectors retain the simulator's std::vector representation.
Allocator behavior, layout and moved-from contents may differ from XP2.

The stream writes 4, the fallback row, the plot-to-row indices and the
rows in allocation order. Loading consumes the first integer without a
version branch. Sequences use unsigned 32-bit lengths and clear before
reading the length (0x1feffc0, 0x1fefe20, 0x20452f0, 0x2ddb820 and
0x2ddf960). IndexList resets before reading. Its payload is a count and
hash/value pairs (0x2194fb0, 0x2194800, 0x2002e80 and 0x2003140).
The caller supplies yield hashes in collection order while the definition
repository is pending. The existing yield codec handles signed 32-bit
values without scaling. Tests use C++ binary streams and synthetic rows.
Truncation throws locally. Engine error handling remains unverified.
