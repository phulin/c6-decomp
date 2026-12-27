#pragma once

#include "Libraries.hpp"

namespace GameCore::Map::Region { struct ContinentMarking; }

#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"

namespace GameCore::Map::Region {

using ContinentList = ::Types::Vector<GameCore::Map::Region::ContinentMarking, ::Types::LinearAlloc::Default<1, 0> >;

} // namespace GameCore::Map::Region
