#pragma once

#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"

// Linux XP2 RVA 0x2167520
inline bool GameCore::AI::BehaviorTree::BehaviorTree::CanRecruit() const { return m_allowRecruiting.get(); }

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26b8400
inline ACTION_STATE BehaviorTree::GetActionState() const {
    ACTION_STATE result = ACTION_STATE::BT_ERROR;
    if (m_numNodes.get()) result = m_actionStates.get()[0];
    return result;
}

} // namespace GameCore::AI::BehaviorTree
