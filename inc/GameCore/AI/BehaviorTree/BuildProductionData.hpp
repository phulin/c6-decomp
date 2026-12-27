#pragma once

#include "Libraries.hpp"

namespace GameCore { struct PlotCoord; }

#include "GameCore/AI/BehaviorTree/SharedData.hpp"
#include "GameCore/IDType.hpp"
#include "uint.hpp"

namespace GameCore::AI::BehaviorTree {

struct BuildProductionData {
    GameCore::AI::BehaviorTree::SharedData<const GameCore::PlotCoord> Location;
    GameCore::AI::BehaviorTree::SharedData<const bool> Release;
    GameCore::IDType ChosenBuilder;
};

} // namespace GameCore::AI::BehaviorTree
