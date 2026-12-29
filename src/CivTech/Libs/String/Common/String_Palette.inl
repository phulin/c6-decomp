#pragma once

#include "CivTech/Libs/String/Common/String_Palette.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "CivTech/Libs/Platform/Common/Platform_Atomics.inl"
#include "CivTech/Libs/Types/Types_EASTLAllocators.inl"

namespace String {

// Linux XP2 RVA 0x290d970
template<class Allocator, class Data>
PaletteT<Allocator, Data>::PaletteT() = default;

} // namespace String
