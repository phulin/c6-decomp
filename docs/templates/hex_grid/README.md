# XP2 dynamic hex grids

The [42 addresses](addresses.tsv) map to [16 template bodies](archetypes.tsv).
Run `python3 tools/hex_grid_assembly.py` to check the pinned ELF, the GNU
listing digest, individual normalized instruction hashes, DWARF owners,
C2 and D2 symbols, caller counts and allocator slots. The compiled probes
check references in optimized x86-64 callers using the four-byte integer
storage path. They do not establish identical compiled code or a live
comparison with the game.

The three DWARF specializations in Math_HexGrid.h lines 39 and 750 have
24-byte data views and 40-byte owners. The data pointer is at 16, the
allocator at 24 and the signed capacity at 32. Region and ocean marks
are one byte each, initialized to 254 and 0 respectively. The local
CachedPlotData type is visible in GDB using
`gdb.lookup_type("CachedPlotData", gdb.block_for_pc(0x2d1ac80))`.
Its only member is int iLandmassID at offset zero. The host names this
type under TerritoryBuilder to let tests exercise the same specialization.

Region construction at 0x2d064e0 and ocean construction at 0x2d1bfc0 resize
and configure three grids apiece before resizing their queues. The host
retains vector queues and two independent axial components. The water
cache at 0x2d1abc0 starts zeroed, then receives a landmass ID or -1 per
plot. Resizing a grid resets the active cells even on reuse. Only growth
or a null buffer enters the freeing and allocating branch. Detaching a
buffer for reuse clears dimensions and pointer while retaining capacity
and wrap. As in these callers, dimensions are nonnegative with a product
that fits signed int, and direct indices must be valid. The three cell
types have trivial copy and destruction. Owner copies are disabled.

The two external aligned heap calls use POSIX allocation and free.
The host ignores diagnostic attribution and throws on allocation failure.
Zero-byte pointer identity and native allocation failure are unverified.
The allocator tests cover dispatch, null release, alignment, exact sizes
and release order. Run the hex_grid, regions and territory_builder checks
for the direct and integrated paths.
