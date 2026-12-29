#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Diplomacy::Deal {

using ItemCreatorMap = eastl::hash_map<unsigned int, unsigned int, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>;

} // namespace GameCore::Diplomacy::Deal
