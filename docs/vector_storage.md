# XP2 vector storage

The pinned module's DWARF entries at 0x88cfc and 0x8cfed describe the
integer and boolean specializations in Types_Vector.h. Both publicly
inherit LinearAlloc::Default<1, 0> (0x86325) and contain a linear block,
a 32-bit unsigned current size and padding. For bool,
eastl::vector preserves addressable elements. The three Military fields
with DefaultInline use eastl::fixed_vector with 64 inline elements.
StaticArray fields use std::array with their DWARF element count.
Neither allocator behavior nor binary compatibility is assumed. The
native offsets beside fields describe XP2 only.

The GameCore IDType typedef at 0xa9e7 resolves to unsigned int.
OperationTeam::begin at 0x214f370 selects the IdList field and dispatches
to the unsigned vector iterator.
