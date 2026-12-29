#pragma once

#include <EASTL/vector.h>
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.h"

namespace GameCore::Diplomacy::Deal { struct WorkingDeal; }

#ifdef _MSC_VER
// XP2's EASTL swap fallback copies elements for unequal allocators.
// The default allocators are interchangeable and deal items are move-only.
namespace eastl {
template <>
inline void vector<GameCore::Diplomacy::Deal::ItemArray::value_type, allocator>::swap(this_type& other) {
    DoSwap(other);
}
}
#endif

#ifdef _MSC_VER
// WorkingDeal owns two unique_ptrs. EASTL's default allocator always compares
// equal, so swapping its vectors only needs to exchange the buffers. Avoid
// instantiating the unequal-allocator fallback that copies every deal.
namespace eastl {
template<>
inline void vector<GameCore::Diplomacy::Deal::WorkingDeal, allocator>::swap(this_type& other) {
    DoSwap(other);
}
} // namespace eastl
#endif
