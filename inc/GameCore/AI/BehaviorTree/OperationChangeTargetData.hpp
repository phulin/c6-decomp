#pragma once

#include "Libraries.hpp"

#include "FixedPointT.hpp"
#include "GameCore/AI/BehaviorTree/SharedData.hpp"
#include "Platform/StaticHeapAllocator.hpp"
#include "String/BasicT.hpp"

namespace GameCore::AI::BehaviorTree {

struct OperationChangeTargetData {
    GameCore::AI::BehaviorTree::SharedData<const FixedPointT<8> > StrengthWithBackup;
    GameCore::AI::BehaviorTree::SharedData<const FixedPointT<8> > StrengthForFailure;
    GameCore::AI::BehaviorTree::SharedData<const bool> FailOnInvalid;
    GameCore::AI::BehaviorTree::SharedData<const ::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > RequiredAiTag;
    GameCore::AI::BehaviorTree::SharedData<const bool> AlwaysSwap;
    bool Fighting;
    bool SwapTarget;
};

} // namespace GameCore::AI::BehaviorTree
