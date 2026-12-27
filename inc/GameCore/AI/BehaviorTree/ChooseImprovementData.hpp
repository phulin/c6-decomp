#pragma once

#include "Libraries.hpp"

namespace GameCore { struct PlotCoord; }

#include "GameCore/AI/BehaviorTree/BehaviorTreePriority.hpp"
#include "GameCore/AI/BehaviorTree/SharedData.hpp"
#include "GameCore/ImprovementTypes.hpp"
#include "GameCore/UnitTypes.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"

namespace GameCore::AI::BehaviorTree {

struct ChooseImprovementData {
    GameCore::AI::BehaviorTree::SharedData<const ::Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, ::Types::LinearAlloc::Default<1, 0> > > ImprovementList;
    GameCore::AI::BehaviorTree::SharedData<::Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, ::Types::LinearAlloc::Default<1, 0> > > BuilderList;
    GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord> ImprovementLocation;
    GameCore::AI::BehaviorTree::SharedData<::Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, ::Types::LinearAlloc::Default<1, 0> > > Improvement;
    GameCore::UnitTypes BuilderType;
};

} // namespace GameCore::AI::BehaviorTree
