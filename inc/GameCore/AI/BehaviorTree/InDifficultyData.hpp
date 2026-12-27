#pragma once

#include "Libraries.hpp"

#include "GameCore/AI/BehaviorTree/SharedData.hpp"
#include "GameCore/HandicapTypes.hpp"
#include "Platform/StaticHeapAllocator.hpp"
#include "String/BasicT.hpp"

namespace GameCore::AI::BehaviorTree {

struct InDifficultyData {
    GameCore::AI::BehaviorTree::SharedData<const ::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > LowEndDifficulty;
    GameCore::AI::BehaviorTree::SharedData<const ::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > HighEndDifficulty;
    GameCore::AI::BehaviorTree::SharedData<const bool> ApplyToOpponent;
    GameCore::AI::BehaviorTree::SharedData<const bool> FailIfOutside;
    GameCore::HandicapTypes LowDifficulty;
    GameCore::HandicapTypes HighDifficulty;
};

} // namespace GameCore::AI::BehaviorTree
