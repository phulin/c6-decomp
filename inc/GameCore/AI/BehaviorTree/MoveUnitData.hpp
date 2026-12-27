#pragma once

#include "Libraries.hpp"

namespace GameCore { struct PlotCoord; }

#include "GameCore/AI/BehaviorTree/BehaviorTreePriority.hpp"
#include "GameCore/AI/BehaviorTree/SharedData.hpp"
#include "GameCore/IDType.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"
#include "uint.hpp"

namespace GameCore::AI::BehaviorTree {

struct MoveUnitData {
    GameCore::AI::BehaviorTree::SharedData<const ::Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, ::Types::LinearAlloc::Default<1, 0> > > UnitList;
    GameCore::AI::BehaviorTree::SharedData<const GameCore::PlotCoord> Location;
    GameCore::AI::BehaviorTree::SharedData<const bool> Release;
    GameCore::AI::BehaviorTree::SharedData<const bool> AllowDanger;
    GameCore::AI::BehaviorTree::SharedData<const int> Range;
    GameCore::IDType ChosenUnit;
};

} // namespace GameCore::AI::BehaviorTree
