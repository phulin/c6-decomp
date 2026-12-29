#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "ArrayMap.hpp"
#include "CivTech/Libs/Types/Types_Vector.parts/DefaultInline.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"

// The set of keys that Data copies and clears are limited to.
namespace Types {
using Entry = pair<unsigned, bool>;
using Filter = ArrayMap<unsigned, bool, 128, 1, 0, Platform::StaticHeapAllocator>;
using Storage = Vector<Entry, LinearAlloc::DefaultInlineStatic<Entry, 128, Platform::StaticHeapAllocator<1, 0>>>;

template Filter::const_iterator Filter::find(const unsigned&) const;
// Linux Civ6 VA 0x31eddc0
template const Entry* Storage::end() const;
// Linux Civ6 VA 0x31edde0
template const Entry* Storage::begin() const;
// Linux Civ6 VA 0x31ede50
template Entry* Storage::end();
// Linux Civ6 VA 0x31edee0
template Entry* Storage::begin();
// Linux Civ6 VA 0x31ee160
template unsigned Storage::size() const;
} // namespace Types
