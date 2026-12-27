#pragma once

#include "Libraries.hpp"

namespace GameCore { struct PlotCoord; }

#include "GameCore/AI/BehaviorTree/BehaviorTreePriority.hpp"
#include "GameCore/AI/BehaviorTree/SharedData.hpp"
#include "GameCore/BuildingTypes.hpp"
#include "GameCore/DistrictTypes.hpp"
#include "GameCore/IDType.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/UnitTypes.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"
#include "uint.hpp"

namespace GameCore::AI::BehaviorTree {

struct BuildFromCityData {
    GameCore::AI::BehaviorTree::SharedData<const ::Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, ::Types::LinearAlloc::Default<1, 0> > > DesiredUnits;
    GameCore::AI::BehaviorTree::SharedData<const ::Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, ::Types::LinearAlloc::Default<1, 0> > > DesiredBuildings;
    GameCore::AI::BehaviorTree::SharedData<const unsigned int> RequiredCity;
    GameCore::AI::BehaviorTree::SharedData<const bool> ReleaseUnitWhenBuilt;
    GameCore::AI::BehaviorTree::SharedData<int> ContractId;
    GameCore::AI::BehaviorTree::SharedData<int> ContractPriority;
    GameCore::AI::BehaviorTree::SharedData<const ::Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, ::Types::LinearAlloc::Default<1, 0> > > DesiredDistricts;
    GameCore::AI::BehaviorTree::SharedData<const GameCore::PlotCoord> DesiredLocation;
    GameCore::AI::BehaviorTree::SharedData<const int> PresentValue;
    GameCore::IDType UnitContract;
    GameCore::IDType ChosenCity;
    bool MakeContract;
    GameCore::PlayerTypes ContractOwner;
};

} // namespace GameCore::AI::BehaviorTree
