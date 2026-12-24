#pragma once

#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "FAutoVariableAccess.inl"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26b8170
inline GameCore::Player::Instance* Manager::GetOwner() {
    return m_player;
}

// Linux XP2 RVA 0x26b82a0
inline GameCore::AI::BehaviorTree::Blackboard & Manager::EditBlackboard() {
    return m_blackboard.edit();
}

} // namespace GameCore::AI::BehaviorTree
