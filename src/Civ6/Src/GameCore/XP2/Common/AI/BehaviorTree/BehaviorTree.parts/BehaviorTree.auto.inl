#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.parts/BehaviorTree.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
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
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
namespace GameCore::AI::BehaviorTree {
inline IDType BehaviorTree::GetControlId() const {
    return m_parent ? m_parent->GetControlId() : m_controlId.get();
}
}
namespace GameCore::AI::BehaviorTree {
inline IDType BehaviorTree::GetTreeId() const {
    return m_parent ? m_parent->GetTreeId() : m_treeId.get();
}
}
namespace GameCore::AI::BehaviorTree {
inline Control::ControlPriority BehaviorTree::GetRequestPriority() const {
    return m_parent ? m_parent->GetRequestPriority() : m_requestPriority.get();
}
}
namespace GameCore::AI::BehaviorTree {
inline int BehaviorTree::CreateChildTree(const ::String::Basic & treeName, const char * tags) {
    return -1;
}
}
namespace GameCore::AI::BehaviorTree {
inline GameCore::AI::BehaviorTree::BehaviorTree & BehaviorTree::GetNextChild() {
    return *this;
}
}
namespace GameCore::AI::BehaviorTree {
inline const Blackboard& BehaviorTree::GetBlackboard() const {
    return m_treeManager->GetBlackboard();
}
}
namespace GameCore::AI::BehaviorTree {
inline Blackboard& BehaviorTree::EditBlackboard() {
    return m_treeManager->EditBlackboard();
}
}
namespace GameCore::AI::BehaviorTree {
inline unsigned int BehaviorTree::DefaultNextIndexFunction(unsigned int index, const GameCore::AI::BehaviorTree::DecisionState & decision) {
    return index + 1;
}
}
