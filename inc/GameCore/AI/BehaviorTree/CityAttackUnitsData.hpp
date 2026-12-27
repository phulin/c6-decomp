#pragma once

#include "Libraries.hpp"

#include "GameCore/AI/BehaviorTree/SharedData.hpp"
#include "GameCore/UnitTypes.hpp"
#include "Platform/StaticHeapAllocator.hpp"
#include "String/BasicT.hpp"
#include "uint.hpp"

namespace GameCore::AI::BehaviorTree {

struct CityAttackUnitsData {
    GameCore::AI::BehaviorTree::SharedData<const ::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > PreferredTag;
    uint TagHash;
    GameCore::UnitTypes AttackedUnit;
};

} // namespace GameCore::AI::BehaviorTree
