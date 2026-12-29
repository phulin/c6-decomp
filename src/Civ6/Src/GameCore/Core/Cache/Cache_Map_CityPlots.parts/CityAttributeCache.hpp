#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map::Plot { class CityAttributes; }

#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_SparseVector.h"
#include "CivTech/Libs/Types/Types_SparseVector.h"

namespace GameCore::Cache::Map {

using CityAttributeCache = ::Types::SparseVector<::Types::SparseVectorNodePolicy<GameCore::Map::Plot::CityAttributes>, ::Types::LinearAlloc::Default<1, 0> >;

} // namespace GameCore::Cache::Map
