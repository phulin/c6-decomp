#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance.parts/EmergencyAlliance.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyGoalText.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyText.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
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
inline void EmergencyAlliance::SetEmergencyText(const char * emergencyText) {
    if (emergencyText) {
        m_EmergencyText = emergencyText;
        m_EmergencyTextHash = GameCore::Utilities::MakeHash(emergencyText);
    } else {
        m_EmergencyText.Empty();
        m_EmergencyTextHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void EmergencyAlliance::SetEmergencyType(const char * emergencyType) {
    if (emergencyType) {
        m_EmergencyType = emergencyType;
        m_EmergencyTypeHash = GameCore::Utilities::MakeHash(emergencyType);
    } else {
        m_EmergencyType.Empty();
        m_EmergencyTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void EmergencyAlliance::SetGoalText(const char * goalText) {
    if (goalText) {
        m_GoalText = goalText;
        m_GoalTextHash = GameCore::Utilities::MakeHash(goalText);
    } else {
        m_GoalText.Empty();
        m_GoalTextHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void EmergencyAlliance::SetGoalTrigger(const char * goalTrigger) {
    if (goalTrigger) {
        m_GoalTrigger = goalTrigger;
        m_GoalTriggerHash = GameCore::Utilities::MakeHash(goalTrigger);
    } else {
        m_GoalTrigger.Empty();
        m_GoalTriggerHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void EmergencyAlliance::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Empty();
}
}
namespace GameCore::Definition {
inline void EmergencyAlliance::SetTrigger(const char * trigger) {
    if (trigger) {
        m_Trigger = trigger;
        m_TriggerHash = GameCore::Utilities::MakeHash(trigger);
    } else {
        m_Trigger.Empty();
        m_TriggerHash = 0;
    }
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
