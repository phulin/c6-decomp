#pragma once

#include "Libraries.hpp"

namespace GameCore::Player {

using UnitHashCountHashMap = eastl::hash_map<unsigned int, unsigned int, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>;

} // namespace GameCore::Player
