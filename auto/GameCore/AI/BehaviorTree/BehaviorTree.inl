#pragma once
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/AI/BehaviorTree/BehaviorTree.inl"
#include "FAutoArchive.hpp"
namespace GameCore::AI::BehaviorTree {
inline void BehaviorTree::AssignTrigger(const GameModifierAnalysis& trigger) {
    m_trigger = trigger;
}
}
namespace GameCore::AI::BehaviorTree {
inline void BehaviorTree::ChangeOwnerName(const ::String::Basic& name) {
    m_ownerName = name;
}
}
namespace GameCore::AI::BehaviorTree {
inline void BehaviorTree::SetPresentValue(GameCore::FixedPoint value) {
    m_presentValue = value;
}
}
namespace GameCore::AI::BehaviorTree {
inline Control::ControlPriority BehaviorTree::GetRecruitPriority() const {
    if (m_recruitPriority != Control::ControlPriority::CP_INVALID_PRIORITY)
        return m_recruitPriority.get();
    return GetRequestPriority();
}
}
namespace GameCore::AI::BehaviorTree {
inline void BehaviorTree::SetRecruitPriority(GameCore::AI::Control::ControlPriority priority) {
    m_recruitPriority = priority;
}
}
namespace GameCore::AI::BehaviorTree {
inline void BehaviorTree::MarkForDestroy() {
    m_markForDestroy = true;
}
}
namespace GameCore::AI::BehaviorTree {
inline const ::String::Basic& BehaviorTree::GetTreeName() const {
    return m_name.get();
}
}
namespace GameCore::AI::BehaviorTree {
inline GameCore::FixedPoint BehaviorTree::GetPresentValue() const {
    return m_presentValue.get();
}
}
namespace GameCore::AI::BehaviorTree {
inline bool BehaviorTree::IsInitialized() const {
    return m_numNodes.get() != 0;
}
}
namespace GameCore::AI::BehaviorTree {
inline void BehaviorTree::Activate() {
    m_isActive = true;
}
}
namespace GameCore::AI::BehaviorTree {
inline void BehaviorTree::SetAllowRecruiting(bool allow) {
    m_allowRecruiting = allow;
}
}
namespace GameCore::AI::BehaviorTree {
inline void BehaviorTree::MakeTemporary() {
    m_isTemporary = true;
}
}
namespace GameCore::AI::BehaviorTree {
inline FAutoArchive & BehaviorTree::GetAutoArchive() {
    return m_syncArchive;
}
}
inline const GameCore::AI::GameModifierAnalysis & GameCore::AI::BehaviorTree::BehaviorTree::GetTrigger() const { return m_trigger.get(); }
