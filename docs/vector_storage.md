# XP2 vector storage

The pinned module's DWARF entries at 0x88cfc and 0x8cfed describe the
integer and boolean specializations in Types_Vector.h. Both publicly
inherit LinearAlloc::Default<1, 0> (0x86325) and contain a linear block,
a 32-bit unsigned current size and padding. The simulator uses ordinary
host allocation and std::vector for the contiguous sequence. For bool,
eastl::vector preserves addressable elements. The three Military fields
with DefaultInline use eastl::fixed_vector with 64 inline elements.
StaticArray fields use std::array with their DWARF element count.
Neither allocator behavior nor binary compatibility is assumed. The
native offsets beside fields describe XP2 only.

The GameCore IDType typedef at 0xa9e7 resolves to unsigned int.
OperationTeam::begin at 0x214f370 selects the IdList field and dispatches
to the unsigned vector iterator. The emergency member list already stores
signed player IDs in the simulator. Its iterators retain that representation.

[Movement node tests](../tests/GameCore/Unit/MovementNodeArray.cpp)
exercise live and cache destination lookups and emergency member ranges.
[Sparse plot tests](../tests/GameCore/Map/SparsePlotData.cpp) cover both
row types. Initialize resets the plot mapping and assigns the fallback
without clearing previously allocated rows. Invalid mutable indices return
the fallback itself. A valid first write allocates a copy. The tests supply
yield values directly. Native yield catalog initialization and sparse
streaming are pending.
