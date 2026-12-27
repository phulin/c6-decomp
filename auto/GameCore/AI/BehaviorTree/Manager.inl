#pragma once
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/AI/BehaviorTree/Blackboard.inl"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
namespace GameCore::AI::BehaviorTree {
inline GameCore::AI::TriggeredTreeVector & Manager::EditTriggeredTrees() {
    return m_triggeredTrees;
}
}
inline const GameCore::AI::BehaviorTree::Blackboard & GameCore::AI::BehaviorTree::Manager::GetBlackboard() const { return m_blackboard.get(); }
