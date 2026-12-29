#pragma once

#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/SharedData.inl"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 template NodeDefinition.Get
template<class T>
SharedData<T>& NodeDefinition::Get(unsigned i) {
    C6_ASSERT(sizeof(SharedData<T>) == sizeof(SharedData<void*>));
    return reinterpret_cast<SharedData<T>&>(Data.GetData.Get[i]);
}

} // namespace GameCore::AI::BehaviorTree
