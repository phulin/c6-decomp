#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

namespace GameCore::Player::Operations {

using HashToStringMap = eastl::map<unsigned int, ::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, eastl::less<unsigned int>, eastl::allocator>;

} // namespace GameCore::Player::Operations
