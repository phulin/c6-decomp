#pragma once

#include "Libraries.hpp"

#include "Platform/StaticHeapAllocator.hpp"
#include "String/BasicT.hpp"

namespace GameCore::Player::Operations {

using HashToStringMap = eastl::map<unsigned int, ::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, eastl::less<unsigned int>, eastl::allocator>;

} // namespace GameCore::Player::Operations
