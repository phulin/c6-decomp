#pragma once

#include "Libraries.hpp"

namespace GameCore { struct PlotCoord; }

#include "GameCore/AI/BehaviorTree/BehaviorTreePriority.hpp"
#include "GameCore/AI/BehaviorTree/SharedData.hpp"
#include "GameCore/BuildingTypes.hpp"
#include "GameCore/CivicTypes.hpp"
#include "GameCore/DistrictTypes.hpp"
#include "GameCore/ImprovementTypes.hpp"
#include "GameCore/TechTypes.hpp"
#include "GameCore/UnitTypes.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"

namespace GameCore::AI::BehaviorTree {

struct DecodeTriggerData {
    GameCore::AI::BehaviorTree::SharedData<::Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, ::Types::LinearAlloc::Default<1, 0> > > OutputUnits;
    GameCore::AI::BehaviorTree::SharedData<::Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, ::Types::LinearAlloc::Default<1, 0> > > OutputBuildings;
    GameCore::AI::BehaviorTree::SharedData<::Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, ::Types::LinearAlloc::Default<1, 0> > > OutputImprovements;
    GameCore::AI::BehaviorTree::SharedData<::Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, ::Types::LinearAlloc::Default<1, 0> > > OutputDistricts;
    GameCore::AI::BehaviorTree::SharedData<unsigned int> OutputCity;
    GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord> OutputLocation;
    GameCore::AI::BehaviorTree::SharedData<::Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, ::Types::LinearAlloc::Default<1, 0> > > OutputTech;
    GameCore::AI::BehaviorTree::SharedData<::Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, ::Types::LinearAlloc::Default<1, 0> > > OutputCivic;
    GameCore::AI::BehaviorTree::SharedData<int> OutputPresentValue;
};

} // namespace GameCore::AI::BehaviorTree
