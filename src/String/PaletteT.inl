#pragma once

#include "String/PaletteT.hpp"
#include "String/PaletteAllocator.inl"
#include "Platform/ReadWriteLock.inl"
#include "Types/EASTL_LocalBlockAllocator.inl"

namespace String {

// Linux XP2 RVA 0x290d970
template<class Allocator, class Data>
PaletteT<Allocator, Data>::PaletteT() = default;

} // namespace String
