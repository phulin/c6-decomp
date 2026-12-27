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

struct ClearPlotData {
    GameCore::AI::BehaviorTree::SharedData<const ::Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, ::Types::LinearAlloc::Default<1, 0> > > BuilderUnit;
    GameCore::AI::BehaviorTree::SharedData<const bool> ReleaseWhenDone;
    GameCore::AI::BehaviorTree::SharedData<const GameCore::PlotCoord> PlotToClear;
    GameCore::AI::BehaviorTree::SharedData<const bool> ResourceHarvesting;
    GameCore::IDType ChosenBuilder;
};

} // namespace GameCore::AI::BehaviorTree
