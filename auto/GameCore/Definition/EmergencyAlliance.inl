#pragma once
#include "GameCore/Definition/EmergencyAlliance.hpp"
#include "GameCore/Definition/EmergencyAlliance.inl"
#include "GameCore/Definition/EmergencyText.hpp"
#include "GameCore/Definition/EmergencyGoalText.hpp"
#include "Database/IDatabaseQuery1.hpp"
inline uint32 GameCore::Definition::EmergencyAlliance::GetTypeHash() const {
    return m_EmergencyTypeHash;
}
inline uint32 GameCore::Definition::EmergencyAlliance::GetTriggerHash() const {
    return m_TriggerHash;
}
inline void GameCore::Definition::EmergencyAlliance::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::EmergencyAlliance::SetDuration(int32 duration) {
    this->m_Duration = duration;
}
inline void GameCore::Definition::EmergencyAlliance::SetIsInformTarget(bool informTarget) {
    this->m_InformTarget = informTarget;
}
inline void GameCore::Definition::EmergencyAlliance::SetIsKillFriendship(bool killFriendship) {
    this->m_KillFriendship = killFriendship;
}
inline void GameCore::Definition::EmergencyAlliance::SetLockoutTime(int32 lockoutTime) {
    this->m_LockoutTime = lockoutTime;
}
inline void GameCore::Definition::EmergencyAlliance::SetIsOpenBorders(bool openBorders) {
    this->m_OpenBorders = openBorders;
}
inline void GameCore::Definition::EmergencyAlliance::SetIsRemovesWarState(bool removesWarState) {
    this->m_RemovesWarState = removesWarState;
}
inline void GameCore::Definition::EmergencyAlliance::SetIsShareVis(bool shareVis) {
    this->m_ShareVis = shareVis;
}
inline void GameCore::Definition::EmergencyAlliance::SetIsWarOnTarget(bool warOnTarget) {
    this->m_WarOnTarget = warOnTarget;
}
inline int32 GameCore::Definition::EmergencyAlliance::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::EmergencyAlliance::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline bool GameCore::Definition::EmergencyAlliance::IsRemovesWarState() const {
    return m_RemovesWarState;
}
inline bool GameCore::Definition::EmergencyAlliance::IsKillFriendship() const {
    return m_KillFriendship;
}
inline bool GameCore::Definition::EmergencyAlliance::IsOpenBorders() const {
    return m_OpenBorders;
}
inline bool GameCore::Definition::EmergencyAlliance::IsShareVis() const {
    return m_ShareVis;
}
namespace GameCore::Definition {
inline void EmergencyAlliance::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Empty();
}
}
namespace GameCore::Definition {
inline void EmergencyAlliance::SetEmergencyTextBlock(const GameCore::Definition::EmergencyText * emergencyTextBlock) { m_EmergencyTextBlock = emergencyTextBlock; }
}
namespace GameCore::Definition {
inline void EmergencyAlliance::SetGoalTextBlock(const GameCore::Definition::EmergencyGoalText * goalTextBlock) { m_GoalTextBlock = goalTextBlock; }
}
namespace GameCore::Definition {
inline void EmergencyAlliance::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * EmergencyAlliance::GetTypeName() const { return m_EmergencyType.c_str(); }
}
namespace GameCore::Definition {
inline const char * EmergencyAlliance::GetName() const { return m_Name.c_str(); }
}
namespace GameCore::Definition {
inline const char * EmergencyAlliance::GetEmergencyType() const { return m_EmergencyType.c_str(); }
}
namespace GameCore::Definition {
inline const char * EmergencyAlliance::GetTargetRequirementSet() const { return m_TargetRequirementSet.IsValid() ? m_TargetRequirementSet.Get().c_str() : nullptr; }
}
namespace GameCore::Definition {
inline const char * EmergencyAlliance::GetMemberRequirementSet() const { return m_MemberRequirementSet.IsValid() ? m_MemberRequirementSet.Get().c_str() : nullptr; }
}
namespace GameCore::Definition {
inline void EmergencyAlliance::SetEffects(EmergencyBuffReferenceCollection && effects) {
    m_Effects = std::move(effects);
}
}
namespace GameCore::Definition {
inline void EmergencyAlliance::SetRewards(EmergencyRewardReferenceCollection && rewards) {
    m_Rewards = std::move(rewards);
}
}
