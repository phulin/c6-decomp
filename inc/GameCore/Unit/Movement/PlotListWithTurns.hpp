#pragma once

#include "Libraries.hpp"

#include "GameCore/Unit/Movement/PlotEntryWithTurns.hpp"
#include "Types/LinearAlloc/DefaultInline.hpp"
#include "Types/Vector.hpp"

namespace GameCore::Unit::Movement {

using PlotListWithTurns = ::Types::Vector<GameCore::Unit::Movement::PlotEntryWithTurns, ::Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntryWithTurns, 256, 51, 0> >;

} // namespace GameCore::Unit::Movement
