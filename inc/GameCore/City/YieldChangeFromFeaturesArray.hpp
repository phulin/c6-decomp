#pragma once

#include "Libraries.hpp"

namespace GameCore::City { struct YieldChangeFromFeatures; }

#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"

namespace GameCore::City {

using YieldChangeFromFeaturesArray = ::Types::Vector<GameCore::City::YieldChangeFromFeatures, ::Types::LinearAlloc::Default<1, 0> >;

} // namespace GameCore::City
