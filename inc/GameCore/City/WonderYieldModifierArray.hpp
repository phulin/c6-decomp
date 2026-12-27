#pragma once

#include "Libraries.hpp"

namespace GameCore::City { struct WonderYieldModifier; }

#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"

namespace GameCore::City {

using WonderYieldModifierArray = ::Types::Vector<GameCore::City::WonderYieldModifier, ::Types::LinearAlloc::Default<1, 0> >;

} // namespace GameCore::City
