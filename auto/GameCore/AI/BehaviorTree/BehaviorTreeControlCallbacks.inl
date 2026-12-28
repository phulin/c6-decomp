#pragma once
#include "GameCore/AI/BehaviorTree/BehaviorTreeControlCallbacks.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.inl"
namespace GameCore::AI::BehaviorTree {
inline BehaviorTreeControlCallbacks::BehaviorTreeControlCallbacks(BehaviorTree* tree)
    : m_parent(tree) {}
}
