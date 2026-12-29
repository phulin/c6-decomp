#pragma once

#include "CivTech/Libs/String/Common/String_Palette.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.parts/PaletteAllocator.inl"
#include "CivTech/Libs/Platform/Common/Platform_Atomics.parts/ReadWriteLock.inl"
#include "CivTech/Libs/Types/Types_EASTLAllocators.parts/EASTL_LocalBlockAllocator.inl"

namespace String {

// Linux XP2 RVA 0x290d970
template<class Allocator, class Data>
PaletteT<Allocator, Data>::PaletteT() = default;

} // namespace String
