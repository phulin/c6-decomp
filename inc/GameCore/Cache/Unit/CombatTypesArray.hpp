#pragma once

#include "Libraries.hpp"

#include "GameCore/CombatTypes.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"

namespace GameCore::Cache::Unit {

using CombatTypesArray = ::Types::Vector<GameCore::CombatTypes, ::Types::LinearAlloc::Default<1, 0> >;

} // namespace GameCore::Cache::Unit
