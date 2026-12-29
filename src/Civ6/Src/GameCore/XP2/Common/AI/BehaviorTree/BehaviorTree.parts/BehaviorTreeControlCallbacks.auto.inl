#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.parts/BehaviorTree.inl"
namespace GameCore::AI::BehaviorTree {
inline BehaviorTreeControlCallbacks::BehaviorTreeControlCallbacks(BehaviorTree* tree)
    : m_parent(tree) {}
}
