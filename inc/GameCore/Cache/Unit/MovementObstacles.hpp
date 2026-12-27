#pragma once

#include "Libraries.hpp"

#include "GameCore/Cache/Unit/PlotList.hpp"
#include "GameCore/Unit/Movement/PlotList.hpp"

namespace GameCore::Cache::Unit {

struct MovementObstacles {
    GameCore::Cache::Unit::PlotList rivers;
};

} // namespace GameCore::Cache::Unit
