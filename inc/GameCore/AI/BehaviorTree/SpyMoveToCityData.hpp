#pragma once

#include "Libraries.hpp"

namespace GameCore { struct PlotCoord; }

#include "GameCore/AI/BehaviorTree/SharedData.hpp"

namespace GameCore::AI::BehaviorTree {

struct SpyMoveToCityData {
    GameCore::AI::BehaviorTree::SharedData<const GameCore::PlotCoord> CityLocation;
    GameCore::AI::BehaviorTree::SharedData<const bool> GoHome;
    int ReturnTurn;
};

} // namespace GameCore::AI::BehaviorTree
