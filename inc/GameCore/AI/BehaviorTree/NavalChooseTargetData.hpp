#pragma once

#include "Libraries.hpp"

#include "GameCore/AI/BehaviorTree/SharedData.hpp"
#include "GameCore/DomainTypes.hpp"
#include "Platform/StaticHeapAllocator.hpp"
#include "String/BasicT.hpp"

namespace GameCore::AI::BehaviorTree {

struct NavalChooseTargetData {
    GameCore::AI::BehaviorTree::SharedData<const ::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > DomainString;
    GameCore::AI::BehaviorTree::SharedData<const bool> FailIfNoTarget;
    GameCore::DomainTypes ActualDomain;
    bool FoundValidTarget;
};

} // namespace GameCore::AI::BehaviorTree
