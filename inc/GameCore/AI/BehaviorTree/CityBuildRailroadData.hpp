#pragma once

#include "Libraries.hpp"

namespace GameCore { struct PlotCoord; }

#include "GameCore/AI/BehaviorTree/SharedData.hpp"
#include "GameCore/IDType.hpp"
#include "uint.hpp"

namespace GameCore::AI::BehaviorTree {

struct CityBuildRailroadData {
    GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord> NextPlot;
    GameCore::IDType OriginCity;
    GameCore::IDType DestinationCity;
};

} // namespace GameCore::AI::BehaviorTree
