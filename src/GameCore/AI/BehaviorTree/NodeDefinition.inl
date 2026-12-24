#pragma once

#include "GameCore/AI/BehaviorTree/NodeDefinition.hpp"
#include "GameCore/AI/BehaviorTree/SharedData.inl"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 template NodeDefinition.Get
template<class T>
SharedData<T>& NodeDefinition::Get(unsigned i) {
    static_assert(sizeof(SharedData<T>) == sizeof(SharedData<void*>));
    return reinterpret_cast<SharedData<T>&>(Data.GetData.Get[i]);
}

} // namespace GameCore::AI::BehaviorTree
