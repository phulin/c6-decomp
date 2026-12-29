#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map::Region { struct ContinentMarking; }

#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::Map::Region {

using ContinentList = ::Types::Vector<GameCore::Map::Region::ContinentMarking, ::Types::LinearAlloc::Default<1, 0> >;

} // namespace GameCore::Map::Region
