#pragma once

#include "FAutoVariableAccess.inl"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"

// Linux XP2 RVA 0x2167520
inline bool GameCore::AI::BehaviorTree::BehaviorTree::CanRecruit() const { return m_allowRecruiting.get(); }
