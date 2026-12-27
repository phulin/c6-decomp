#pragma once

#include "Libraries.hpp"

namespace GameCore { struct PlotCoord; }

#include "GameCore/AI/BehaviorTree/SharedData.hpp"
#include "GameCore/IDType.hpp"
#include "uint.hpp"

namespace GameCore::AI::BehaviorTree {

struct ArcheologistDigData {
    GameCore::AI::BehaviorTree::SharedData<const GameCore::PlotCoord> GoalPlot;
    GameCore::IDType ChosenUnit;
};

} // namespace GameCore::AI::BehaviorTree
