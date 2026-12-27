#pragma once

#include "Libraries.hpp"

#include "GameCore/AI/BehaviorTree/ImprovementPriority.hpp"
#include "GameCore/AI/BehaviorTree/SharedData.hpp"
#include "Platform/StaticHeapAllocator.hpp"
#include "String/BasicT.hpp"

namespace GameCore::AI::BehaviorTree {

struct OperationAirAssaultData {
    GameCore::AI::BehaviorTree::SharedData<const int> ImprovementPriority;
    GameCore::AI::BehaviorTree::SharedData<const int> CombatDistrictPriority;
    GameCore::AI::BehaviorTree::SharedData<const int> PassiveDistrictPriority;
    GameCore::AI::BehaviorTree::SharedData<const ::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > AirBomberUnitType;
    GameCore::AI::BehaviorTree::SharedData<const int> PresentValue;
    int ContractId;
};

} // namespace GameCore::AI::BehaviorTree
