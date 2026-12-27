#pragma once

#include "Libraries.hpp"

namespace GameCore { struct PlotCoord; }

#include "GameCore/AI/BehaviorTree/BehaviorTreePriority.hpp"
#include "GameCore/AI/BehaviorTree/SharedData.hpp"
#include "GameCore/BuildingTypes.hpp"
#include "GameCore/DistrictTypes.hpp"
#include "GameCore/FeatureTypes.hpp"
#include "GameCore/ImprovementTypes.hpp"
#include "GameCore/UnitTypes.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"

namespace GameCore::AI::BehaviorTree {

struct CheckPlotData {
    GameCore::AI::BehaviorTree::SharedData<const GameCore::PlotCoord> PlotToCheck;
    GameCore::AI::BehaviorTree::SharedData<const ::Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, ::Types::LinearAlloc::Default<1, 0> > > DistrictToCheck;
    GameCore::AI::BehaviorTree::SharedData<const ::Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, ::Types::LinearAlloc::Default<1, 0> > > BuildingsToCheck;
    GameCore::AI::BehaviorTree::SharedData<const ::Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, ::Types::LinearAlloc::Default<1, 0> > > ImprovementsToCheck;
    GameCore::AI::BehaviorTree::SharedData<bool> HarvestResource;
    GameCore::AI::BehaviorTree::SharedData<::Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, ::Types::LinearAlloc::Default<1, 0> > > BuilderList;
    GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord> PlotToMove;
    GameCore::UnitTypes BuilderType;
    GameCore::FeatureTypes BlockingFeature;
};

} // namespace GameCore::AI::BehaviorTree
