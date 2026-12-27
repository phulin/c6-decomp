#pragma once

#include "Libraries.hpp"

#include "GameCore/AI/BehaviorTree/SharedData.hpp"
#include "GameCore/ImprovementTypes.hpp"
#include "Platform/StaticHeapAllocator.hpp"
#include "String/BasicT.hpp"
#include "uint.hpp"

namespace GameCore::AI::BehaviorTree {

struct BuildMilitaryImprovementData {
    GameCore::AI::BehaviorTree::SharedData<const bool> DefensiveBuilding;
    GameCore::AI::BehaviorTree::SharedData<const ::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > ImprovementName;
    uint SpecificWorker;
    GameCore::ImprovementTypes SpecificImprovement;
};

} // namespace GameCore::AI::BehaviorTree
