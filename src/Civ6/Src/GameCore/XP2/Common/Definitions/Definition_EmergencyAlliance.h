#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class EmergencyGoalText; }
namespace GameCore::Definition { class EmergencyText; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class EmergencyAlliance final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_EmergencyTextHash;
    uint32 m_EmergencyTypeHash;
    uint32 m_GoalTextHash;
    uint32 m_GoalTriggerHash;
    uint32 m_TriggerHash;
    int32 m_Duration;
    int32 m_LockoutTime;
    ::String::Basic m_EmergencyText;
    ::String::Basic m_EmergencyType;
    ::String::Basic m_GoalText;
    ::String::Basic m_GoalTrigger;
    ::String::Basic m_Name;
    ::String::Basic m_Trigger;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_MemberRequirementSet;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_TargetRequirementSet;
    bool m_InformTarget : 1;
    bool m_KillFriendship : 1;
    bool m_OpenBorders : 1;
    bool m_RemovesWarState : 1;
    bool m_ShareVis : 1;
    bool m_WarOnTarget : 1;
    GameCore::Definition::EmergencyBuffReferenceCollection m_Effects;
    const GameCore::Definition::EmergencyText * m_EmergencyTextBlock;
    const GameCore::Definition::EmergencyGoalText * m_GoalTextBlock;
    GameCore::Definition::EmergencyRewardReferenceCollection m_Rewards;
public:
    // XP2 declaration 0x2230ed0
    EmergencyAlliance() = default;
    // XP2 declaration 0x227b340
    // XP2 declaration 0x227b3c0
    EmergencyAlliance(const GameCore::Definition::EmergencyAlliance &);
    EmergencyAlliance(GameCore::Definition::EmergencyAlliance &&);
    GameCore::Definition::EmergencyAlliance & operator=(const GameCore::Definition::EmergencyAlliance &);
    GameCore::Definition::EmergencyAlliance & operator=(GameCore::Definition::EmergencyAlliance &&);
    // XP2 declaration 0x228d1c0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2231000
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x2038de0
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22c55c0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2159930
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231bbb0
    const char * GetTypeName() const;
    // XP2 declaration 0x272ebc0
    int32 GetDuration() const;
    // XP2 declaration 0x2231010
    void SetDuration(int32 duration);
    const char * GetEmergencyText() const;
    uint32 GetEmergencyTextHash() const;
    // XP2 declaration 0x21f5d50
    void SetEmergencyText(const char * emergencyText);
    // XP2 declaration 0x2938bf0
    const char * GetEmergencyType() const;
    // XP2 declaration 0x203bb60
    uint32 GetEmergencyTypeHash() const;
    // XP2 declaration 0x21f5d90
    void SetEmergencyType(const char * emergencyType);
    const char * GetGoalText() const;
    uint32 GetGoalTextHash() const;
    // XP2 declaration 0x21f5dd0
    void SetGoalText(const char * goalText);
    const char * GetGoalTrigger() const;
    // XP2 declaration 0x21d6950
    uint32 GetGoalTriggerHash() const;
    // XP2 declaration 0x21f5e10
    void SetGoalTrigger(const char * goalTrigger);
    bool IsInformTarget() const;
    // XP2 declaration 0x2231020
    void SetIsInformTarget(bool informTarget);
    // XP2 declaration 0x2938f40
    bool IsKillFriendship() const;
    // XP2 declaration 0x2231040
    void SetIsKillFriendship(bool killFriendship);
    // XP2 declaration 0x2938c00
    int32 GetLockoutTime() const;
    // XP2 declaration 0x2231060
    void SetLockoutTime(int32 lockoutTime);
    // XP2 declaration 0x2938eb0
    const char * GetMemberRequirementSet() const;
    // XP2 declaration 0x21f5e50
    void SetMemberRequirementSet(const char * memberRequirementSet);
    // XP2 declaration 0x272ea20
    const char * GetName() const;
    // XP2 declaration 0x21f5eb0
    void SetName(const char * name);
    // XP2 declaration 0x2938f50
    bool IsOpenBorders() const;
    // XP2 declaration 0x2231070
    void SetIsOpenBorders(bool openBorders);
    // XP2 declaration 0x2938f30
    bool IsRemovesWarState() const;
    // XP2 declaration 0x2231090
    void SetIsRemovesWarState(bool removesWarState);
    // XP2 declaration 0x2938f60
    bool IsShareVis() const;
    // XP2 declaration 0x22310b0
    void SetIsShareVis(bool shareVis);
    // XP2 declaration 0x2938d50
    const char * GetTargetRequirementSet() const;
    // XP2 declaration 0x21f5ed0
    void SetTargetRequirementSet(const char * targetRequirementSet);
    const char * GetTrigger() const;
    // XP2 declaration 0x21d6960
    uint32 GetTriggerHash() const;
    // XP2 declaration 0x21f5f30
    void SetTrigger(const char * trigger);
    // XP2 declaration 0x206dd40
    bool IsWarOnTarget() const;
    // XP2 declaration 0x22310d0
    void SetIsWarOnTarget(bool warOnTarget);
    // XP2 declaration 0x272e8e0
    const GameCore::Definition::EmergencyBuffReferenceCollection & GetEffects() const;
    // XP2 declaration 0x228ffb0
    void SetEffects(GameCore::Definition::EmergencyBuffReferenceCollection && effects);
    // XP2 declaration 0x272ea30
    const GameCore::Definition::EmergencyText * GetEmergencyTextBlock() const;
    // XP2 declaration 0x22900d0
    void SetEmergencyTextBlock(const GameCore::Definition::EmergencyText * emergencyTextBlock);
    // XP2 declaration 0x272eaa0
    const GameCore::Definition::EmergencyGoalText * GetGoalTextBlock() const;
    // XP2 declaration 0x2290160
    void SetGoalTextBlock(const GameCore::Definition::EmergencyGoalText * goalTextBlock);
    // XP2 declaration 0x272e950
    const GameCore::Definition::EmergencyRewardReferenceCollection & GetRewards() const;
    // XP2 declaration 0x2290450
    void SetRewards(GameCore::Definition::EmergencyRewardReferenceCollection && rewards);
    // XP2 declaration 0x231bb80
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class EmergencyAlliance; }

namespace GameCore::Definition {

class EmergencyAllianceCollectionBuilder {
public:
    // XP2 declaration 0x21f5f70
    static GameCore::Definition::EmergencyAlliance * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f6210
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f6220
    static const char * GetBuilderSql();
};

// Linux XP2 RVA 0x272e8e0
inline const EmergencyBuffReferenceCollection & EmergencyAlliance::GetEffects() const {
    return m_Effects;
}

// Linux XP2 RVA 0x2038de0
inline uint32 EmergencyAlliance::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x206dd40
inline bool EmergencyAlliance::IsWarOnTarget() const {
    return m_WarOnTarget;
}

// Linux XP2 RVA 0x272e950
inline const EmergencyRewardReferenceCollection & EmergencyAlliance::GetRewards() const {
    return m_Rewards;
}

// Linux XP2 RVA 0x203bb60
inline uint32 EmergencyAlliance::GetEmergencyTypeHash() const {
    return m_EmergencyTypeHash;
}

// Linux XP2 RVA 0x21d6950
inline uint32 EmergencyAlliance::GetGoalTriggerHash() const {
    return m_GoalTriggerHash;
}

// Linux XP2 RVA 0x2938c00
inline int32 EmergencyAlliance::GetLockoutTime() const {
    return m_LockoutTime;
}

} // namespace GameCore::Definition

#include "CivTech/Libs/Database/include/Database_Interfaces.h"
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

namespace GameCore::Definition {

// Linux XP2 RVA 0x272ea30
inline const EmergencyText * EmergencyAlliance::GetEmergencyTextBlock() const { return m_EmergencyTextBlock; }

// Linux XP2 RVA 0x272eaa0
inline const EmergencyGoalText * EmergencyAlliance::GetGoalTextBlock() const { return m_GoalTextBlock; }

// Linux XP2 RVA 0x272ebc0
inline int32 EmergencyAlliance::GetDuration() const {
    return m_Duration;
}

} // namespace GameCore::Definition

namespace Database { class IDatabaseConnection1; }

namespace GameCore::Definition {

// XP2 declaration 0x21f6230
void ResolveReferences_EmergencyAllianceEffects(::Database::IDatabaseConnection1 * db, GameCore::Definition::EmergencyAllianceCollection & emergencyAlliance, const GameCore::Definition::EmergencyBuffCollection & emergencyBuffDefinitions);
// XP2 declaration 0x21f6240
void ResolveReferences_EmergencyAllianceEmergencyTextBlock(::Database::IDatabaseConnection1 * db, GameCore::Definition::EmergencyAllianceCollection & emergencyAlliance, const GameCore::Definition::EmergencyTextCollection & emergencyTextDefinitions);
// XP2 declaration 0x21f6250
void ResolveReferences_EmergencyAllianceGoalTextBlock(::Database::IDatabaseConnection1 * db, GameCore::Definition::EmergencyAllianceCollection & emergencyAlliance, const GameCore::Definition::EmergencyGoalTextCollection & emergencyGoalTextDefinitions);
// XP2 declaration 0x21f6260
void ResolveReferences_EmergencyAllianceRewards(::Database::IDatabaseConnection1 * db, GameCore::Definition::EmergencyAllianceCollection & emergencyAlliance, const GameCore::Definition::EmergencyRewardCollection & emergencyRewardDefinitions);

} // namespace GameCore::Definition
