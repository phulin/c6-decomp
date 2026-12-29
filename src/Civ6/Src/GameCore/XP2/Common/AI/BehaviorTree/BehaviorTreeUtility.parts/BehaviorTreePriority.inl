#pragma once

#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 template BehaviorTreePriority.default
template<class T>
BehaviorTreePriority<T>::BehaviorTreePriority()
    : Item(static_cast<T>(-1)), NumTurns(-1), Priority(BEHAVIOR_TREE_PRIORITY::BTP_NO_PRIORITY) {}

// Linux XP2 template BehaviorTreePriority.value
template<class T>
BehaviorTreePriority<T>::BehaviorTreePriority(T item, int turns, BEHAVIOR_TREE_PRIORITY priority)
    : Item(item), NumTurns(turns), Priority(priority) {}

// Linux XP2 template BehaviorTreePriority.less
template<class T>
bool BehaviorTreePriority<T>::operator<(const BehaviorTreePriority& other) const {
    if (Priority > other.Priority) return true;
    if (Priority == other.Priority) return NumTurns < other.NumTurns;
    return false;
}

} // namespace GameCore::AI::BehaviorTree
