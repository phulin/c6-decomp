#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Utilities {

using AliasMap = eastl::hash_map<unsigned int, eastl::vector<unsigned int, eastl::allocator>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>;

} // namespace GameCore::Utilities
