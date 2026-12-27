#pragma once

#include "Libraries.hpp"

namespace GameCore { struct PlotCoord; }

#include "GameCore/AI/BehaviorTree/BehaviorTreePriority.hpp"
#include "GameCore/AI/BehaviorTree/SharedData.hpp"
#include "GameCore/IDType.hpp"
#include "GameCore/ImprovementTypes.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"
#include "uint.hpp"

namespace GameCore::AI::BehaviorTree {

struct BuildImprovementData {
    GameCore::AI::BehaviorTree::SharedData<const ::Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, ::Types::LinearAlloc::Default<1, 0> > > WorkerList;
    GameCore::AI::BehaviorTree::SharedData<const GameCore::PlotCoord> ImprovementLocation;
    GameCore::AI::BehaviorTree::SharedData<const ::Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, ::Types::LinearAlloc::Default<1, 0> > > ImprovementList;
    GameCore::AI::BehaviorTree::SharedData<const bool> Release;
    GameCore::AI::BehaviorTree::SharedData<const GameCore::PlotCoord> BuilderLocation;
    GameCore::IDType ChosenBuilder;
    GameCore::ImprovementTypes ChosenImprovement;
    bool Repairing;
};

} // namespace GameCore::AI::BehaviorTree
