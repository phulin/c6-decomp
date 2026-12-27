#pragma once

#include "Libraries.hpp"

namespace GameCore::Map::Plot { class CityAttributes; }

#include "Types/LinearAlloc/Default.hpp"
#include "Types/SparseVector.hpp"
#include "Types/SparseVectorNodePolicy.hpp"

namespace GameCore::Cache::Map {

using CityAttributeCache = ::Types::SparseVector<::Types::SparseVectorNodePolicy<GameCore::Map::Plot::CityAttributes>, ::Types::LinearAlloc::Default<1, 0> >;

} // namespace GameCore::Cache::Map
