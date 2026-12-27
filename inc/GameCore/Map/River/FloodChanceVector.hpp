#pragma once

#include "Libraries.hpp"

#include "FixedPointT.hpp"

namespace GameCore::Map::River {

using FloodChanceVector = eastl::vector<FixedPointT<8>, eastl::allocator>;

} // namespace GameCore::Map::River
