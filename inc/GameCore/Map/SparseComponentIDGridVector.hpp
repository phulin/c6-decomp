#pragma once

#include "Libraries.hpp"

namespace GameCore::Map { struct SparseComponentIDGridEntry; }

#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"

namespace GameCore::Map {

using SparseComponentIDGridVector = ::Types::Vector<GameCore::Map::SparseComponentIDGridEntry, ::Types::LinearAlloc::Default<1, 0> >;

} // namespace GameCore::Map
