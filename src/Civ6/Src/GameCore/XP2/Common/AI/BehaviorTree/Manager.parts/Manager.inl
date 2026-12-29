#pragma once

#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Manager.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"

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
