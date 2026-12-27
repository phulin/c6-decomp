#pragma once

#include "Libraries.hpp"

namespace GameCore::City { struct FeatureAppealModifier; }

#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"

namespace GameCore::City {

using FeatureAppealModifierArray = ::Types::Vector<GameCore::City::FeatureAppealModifier, ::Types::LinearAlloc::Default<1, 0> >;

} // namespace GameCore::City
