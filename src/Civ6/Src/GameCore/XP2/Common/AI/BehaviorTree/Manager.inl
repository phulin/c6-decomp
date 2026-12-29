#pragma once

#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Manager.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.parts/Blackboard.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
namespace GameCore::AI::BehaviorTree {
inline GameCore::AI::TriggeredTreeVector & Manager::EditTriggeredTrees() {
    return m_triggeredTrees;
}
}
inline const GameCore::AI::BehaviorTree::Blackboard & GameCore::AI::BehaviorTree::Manager::GetBlackboard() const { return m_blackboard.get(); }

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
