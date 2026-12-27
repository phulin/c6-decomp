#pragma once

#include "Libraries.hpp"

#include "GameCore/AI/BehaviorTree/SharedData.hpp"
#include "GameCore/UnitAITypes.hpp"
#include "Platform/StaticHeapAllocator.hpp"
#include "String/BasicT.hpp"

namespace GameCore::AI::BehaviorTree {

struct OperationMoveData {
    GameCore::AI::BehaviorTree::SharedData<const int> MovePosition;
    GameCore::AI::BehaviorTree::SharedData<const int> NearestUnit;
    GameCore::AI::BehaviorTree::SharedData<const bool> IgnoreNewRecruits;
    GameCore::AI::BehaviorTree::SharedData<const int> InterUnitDistance;
    GameCore::AI::BehaviorTree::SharedData<const ::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > LeaderUnitTag;
    GameCore::AI::BehaviorTree::SharedData<const bool> AlwaysRunning;
    GameCore::AI::BehaviorTree::SharedData<const bool> CanExplore;
    bool GoodPosition;
    int RequestId;
    int VerifyRequestId;
    GameCore::UnitAITypes LeaderAiType;
};

} // namespace GameCore::AI::BehaviorTree
