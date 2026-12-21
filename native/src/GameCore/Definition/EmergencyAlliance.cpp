#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include <utility>
#include "GameCore/Definition/EmergencyAlliance.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/EmergencyGoalText.hpp"
#include "GameCore/Definition/EmergencyText.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x2038de0
uint32 GameCore::Definition::EmergencyAlliance::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x203bb60
uint32 GameCore::Definition::EmergencyAlliance::GetEmergencyTypeHash() const {
    return m_EmergencyTypeHash;
}

// Linux XP2 RVA 0x206dd40
bool GameCore::Definition::EmergencyAlliance::IsWarOnTarget() const {
    return m_WarOnTarget;
}

// Linux XP2 RVA 0x2159930
uint32 GameCore::Definition::EmergencyAlliance::GetTypeHash() const {
    return m_EmergencyTypeHash;
}

// Linux XP2 RVA 0x21d6950
uint32 GameCore::Definition::EmergencyAlliance::GetGoalTriggerHash() const {
    return m_GoalTriggerHash;
}

// Linux XP2 RVA 0x21d6960
uint32 GameCore::Definition::EmergencyAlliance::GetTriggerHash() const {
    return m_TriggerHash;
}

// Linux XP2 RVA 0x2231000
void GameCore::Definition::EmergencyAlliance::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2231010
void GameCore::Definition::EmergencyAlliance::SetDuration(int32 duration) {
    this->m_Duration = duration;
}

// Linux XP2 RVA 0x2231020
void GameCore::Definition::EmergencyAlliance::SetIsInformTarget(bool informTarget) {
    this->m_InformTarget = informTarget;
}

// Linux XP2 RVA 0x2231040
void GameCore::Definition::EmergencyAlliance::SetIsKillFriendship(bool killFriendship) {
    this->m_KillFriendship = killFriendship;
}

// Linux XP2 RVA 0x2231060
void GameCore::Definition::EmergencyAlliance::SetLockoutTime(int32 lockoutTime) {
    this->m_LockoutTime = lockoutTime;
}

// Linux XP2 RVA 0x2231070
void GameCore::Definition::EmergencyAlliance::SetIsOpenBorders(bool openBorders) {
    this->m_OpenBorders = openBorders;
}

// Linux XP2 RVA 0x2231090
void GameCore::Definition::EmergencyAlliance::SetIsRemovesWarState(bool removesWarState) {
    this->m_RemovesWarState = removesWarState;
}

// Linux XP2 RVA 0x22310b0
void GameCore::Definition::EmergencyAlliance::SetIsShareVis(bool shareVis) {
    this->m_ShareVis = shareVis;
}

// Linux XP2 RVA 0x22310d0
void GameCore::Definition::EmergencyAlliance::SetIsWarOnTarget(bool warOnTarget) {
    this->m_WarOnTarget = warOnTarget;
}

// Linux XP2 RVA 0x228d1c0
int32 GameCore::Definition::EmergencyAlliance::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22c55c0
void GameCore::Definition::EmergencyAlliance::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x272ebc0
int32 GameCore::Definition::EmergencyAlliance::GetDuration() const {
    return m_Duration;
}

// Linux XP2 RVA 0x2938c00
int32 GameCore::Definition::EmergencyAlliance::GetLockoutTime() const {
    return m_LockoutTime;
}

// Linux XP2 RVA 0x2938f30
bool GameCore::Definition::EmergencyAlliance::IsRemovesWarState() const {
    return m_RemovesWarState;
}

// Linux XP2 RVA 0x2938f40
bool GameCore::Definition::EmergencyAlliance::IsKillFriendship() const {
    return m_KillFriendship;
}

// Linux XP2 RVA 0x2938f50
bool GameCore::Definition::EmergencyAlliance::IsOpenBorders() const {
    return m_OpenBorders;
}

// Linux XP2 RVA 0x2938f60
bool GameCore::Definition::EmergencyAlliance::IsShareVis() const {
    return m_ShareVis;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f5d50
void EmergencyAlliance::SetEmergencyText(const char * emergencyText) {
    if (emergencyText) {
        m_EmergencyText = emergencyText;
        m_EmergencyTextHash = GameCore::Utilities::MakeHash(emergencyText);
    } else {
        m_EmergencyText.Empty();
        m_EmergencyTextHash = 0;
    }
}

// Linux XP2 RVA 0x21f5d90
void EmergencyAlliance::SetEmergencyType(const char * emergencyType) {
    if (emergencyType) {
        m_EmergencyType = emergencyType;
        m_EmergencyTypeHash = GameCore::Utilities::MakeHash(emergencyType);
    } else {
        m_EmergencyType.Empty();
        m_EmergencyTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21f5dd0
void EmergencyAlliance::SetGoalText(const char * goalText) {
    if (goalText) {
        m_GoalText = goalText;
        m_GoalTextHash = GameCore::Utilities::MakeHash(goalText);
    } else {
        m_GoalText.Empty();
        m_GoalTextHash = 0;
    }
}

// Linux XP2 RVA 0x21f5e10
void EmergencyAlliance::SetGoalTrigger(const char * goalTrigger) {
    if (goalTrigger) {
        m_GoalTrigger = goalTrigger;
        m_GoalTriggerHash = GameCore::Utilities::MakeHash(goalTrigger);
    } else {
        m_GoalTrigger.Empty();
        m_GoalTriggerHash = 0;
    }
}

// Linux XP2 RVA 0x21f5e50
void EmergencyAlliance::SetMemberRequirementSet(const char * memberRequirementSet) {
    if (memberRequirementSet) m_MemberRequirementSet = memberRequirementSet;
    else m_MemberRequirementSet.Clear();
}

// Linux XP2 RVA 0x21f5eb0
void EmergencyAlliance::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Empty();
}

// Linux XP2 RVA 0x21f5ed0
void EmergencyAlliance::SetTargetRequirementSet(const char * targetRequirementSet) {
    if (targetRequirementSet) m_TargetRequirementSet = targetRequirementSet;
    else m_TargetRequirementSet.Clear();
}

// Linux XP2 RVA 0x21f5f30
void EmergencyAlliance::SetTrigger(const char * trigger) {
    if (trigger) {
        m_Trigger = trigger;
        m_TriggerHash = GameCore::Utilities::MakeHash(trigger);
    } else {
        m_Trigger.Empty();
        m_TriggerHash = 0;
    }
}

// Linux XP2 RVA 0x22900d0
void EmergencyAlliance::SetEmergencyTextBlock(const GameCore::Definition::EmergencyText * emergencyTextBlock) { m_EmergencyTextBlock = emergencyTextBlock; }

// Linux XP2 RVA 0x2290160
void EmergencyAlliance::SetGoalTextBlock(const GameCore::Definition::EmergencyGoalText * goalTextBlock) { m_GoalTextBlock = goalTextBlock; }

// Linux XP2 RVA 0x231bb80
void EmergencyAlliance::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231bbb0
const char * EmergencyAlliance::GetTypeName() const { return m_EmergencyType.c_str(); }

// Linux XP2 RVA 0x272ea20
const char * EmergencyAlliance::GetName() const { return m_Name.c_str(); }

// Linux XP2 RVA 0x272ea30
const GameCore::Definition::EmergencyText * EmergencyAlliance::GetEmergencyTextBlock() const { return m_EmergencyTextBlock; }

// Linux XP2 RVA 0x272eaa0
const GameCore::Definition::EmergencyGoalText * EmergencyAlliance::GetGoalTextBlock() const { return m_GoalTextBlock; }

// Linux XP2 RVA 0x2938bf0
const char * EmergencyAlliance::GetEmergencyType() const { return m_EmergencyType.c_str(); }

// Linux XP2 RVA 0x2938d50
const char * EmergencyAlliance::GetTargetRequirementSet() const { return m_TargetRequirementSet.IsValid() ? m_TargetRequirementSet.Get().c_str() : nullptr; }

// Linux XP2 RVA 0x2938eb0
const char * EmergencyAlliance::GetMemberRequirementSet() const { return m_MemberRequirementSet.IsValid() ? m_MemberRequirementSet.Get().c_str() : nullptr; }

// Linux XP2 RVA 0x2230ed0
EmergencyAlliance::EmergencyAlliance() = default;

// Linux XP2 RVA 0x227b340
// Linux XP2 RVA 0x227b3c0
EmergencyAlliance::~EmergencyAlliance() = default;

// Linux XP2 RVA 0x272e8e0
const EmergencyBuffReferenceCollection & EmergencyAlliance::GetEffects() const {
    return m_Effects;
}

// Linux XP2 RVA 0x228ffb0
void EmergencyAlliance::SetEffects(EmergencyBuffReferenceCollection && effects) {
    m_Effects = std::move(effects);
}

// Linux XP2 RVA 0x272e950
const EmergencyRewardReferenceCollection & EmergencyAlliance::GetRewards() const {
    return m_Rewards;
}

// Linux XP2 RVA 0x2290450
void EmergencyAlliance::SetRewards(EmergencyRewardReferenceCollection && rewards) {
    m_Rewards = std::move(rewards);
}

} // namespace GameCore::Definition
