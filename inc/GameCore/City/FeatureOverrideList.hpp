#pragma once

#include "Libraries.hpp"

namespace GameCore::City { struct FeatureOverride; }

#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"

namespace GameCore::City {

using FeatureOverrideList = ::Types::Vector<GameCore::City::FeatureOverride, ::Types::LinearAlloc::Default<1, 0> >;

} // namespace GameCore::City
