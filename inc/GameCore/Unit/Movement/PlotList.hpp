#pragma once

#include "Libraries.hpp"

#include "GameCore/Unit/Movement/PlotEntry.hpp"
#include "Types/LinearAlloc/DefaultInline.hpp"
#include "Types/Vector.hpp"

namespace GameCore::Unit::Movement {

using PlotList = ::Types::Vector<GameCore::Unit::Movement::PlotEntry, ::Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256, 51, 0> >;

} // namespace GameCore::Unit::Movement
