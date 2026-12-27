#pragma once

#include "Libraries.hpp"

namespace GameCore { struct PlotCoord; }

#include "GameCore/AI/BehaviorTree/BehaviorTreePriority.hpp"
#include "GameCore/AI/BehaviorTree/SharedData.hpp"
#include "GameCore/UnitTypes.hpp"
#include "Platform/StaticHeapAllocator.hpp"
#include "String/BasicT.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"

namespace GameCore::AI::BehaviorTree {

struct FindUnitsData {
    GameCore::AI::BehaviorTree::SharedData<::Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, ::Types::LinearAlloc::Default<1, 0> > > NeededUnits;
    GameCore::AI::BehaviorTree::SharedData<const GameCore::PlotCoord> GoalLocation;
    GameCore::AI::BehaviorTree::SharedData<::Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, ::Types::LinearAlloc::Default<1, 0> > > LocatedUnits;
    GameCore::AI::BehaviorTree::SharedData<bool> UpgradeableUnits;
    GameCore::AI::BehaviorTree::SharedData<const ::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > UnitTypeName;
};

} // namespace GameCore::AI::BehaviorTree
