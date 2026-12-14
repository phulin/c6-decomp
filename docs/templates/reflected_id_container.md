# Reflected player lists

The native symbol index classifies the three ReflectedIDContainer instantiations
as library code. Their player-facing methods are recorded in
[the player cache table](../functions/player_cache.tsv). The template in
[ReflectedIDContainer.hpp](../../include/GameCore/Cache/ReflectedIDContainer.hpp)
implements the shared storage used by these methods.

| XP2 operation | City | District | Unit |
| --- | --- | --- | --- |
| Construct | 0x27c9690 | 0x27d1600 | 0x27f3b10 |
| Destruct | 0x27c96b0 | 0x27d1620 | 0x27f3b30 |
| Clear | 0x27c97b0 | 0x27d1720 | 0x27f3c30 |
| Destroy | 0x27c9a90 | 0x27d1920 | 0x27f4050 |
| Find | 0x27c9920 | 0x27d17c0 | 0x27f3fb0 |
| Const Begin | 0x27c9a40 | 0x2c8f650 | 0x278b060 |
| Const End | 0x27c9a10 | 0x2c8f670 | 0x278b0a0 |
| AddAt | 0x27c96e0 | 0x27d1650 | 0x27f3b60 |
| Remove | 0x27c9850 | 0x27d1820 | 0x27f3e80 |

GNU listings for construction, destruction, clear, destroy, find and removal
match across all three after normalizing addresses and instance names.
The player constructor at 0x27e2060 constructs each list owner with the same
parent and unwinds in reverse order. The default destructor probe for
0x27e33e0 emitted the same 18 child destructor calls as XP2. The host EASTL
vector uses 24 bytes where XP2 uses 32, so each list owner is 56 bytes
instead of 64. No native memory overlay is used.

District Reserve (0x27d1a10) grows by whole eight-slot blocks. AddBlock
(0x27d1a90) allocates 0x380 bytes, with eight 24-byte entries before the
eight 0x58-byte instances. The host uses aligned storage and ordinary C++
allocation. Allocation failure follows host exceptions. Lookup rejects
0xffffffff before masking to 16 bits. Duplicate insertion returns the
occupant. Removal leaves the high index unchanged. Clear destroys occupied
slots in block order and retains storage, while Destroy releases blocks.

The computed player_lists and district_cache checks in
[accessors.cpp](../../tests/GameCore/Cache/accessors.cpp) cover sparse district
slots, insertion order, unlinking, reuse and owned child arrays. City and
unit checks cover empty lists only. Their instance construction and
destruction are still pending. The player district event at 0x27d1560 also
updates the map, so only the individual district event copy at 0x27282f0
is covered here. No live game comparison was performed.
