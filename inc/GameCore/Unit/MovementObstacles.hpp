#pragma once

#include "Libraries.hpp"

#include "GameCore/Unit/Movement/PlotList.hpp"

namespace GameCore::Unit {

struct MovementObstacles {
    GameCore::Unit::Movement::PlotList rivers;
};

} // namespace GameCore::Unit
