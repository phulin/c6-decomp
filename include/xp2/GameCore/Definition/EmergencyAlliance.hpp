#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class EmergencyAlliance : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21f5d50
    void SetEmergencyText(const char * emergencyText);
    // XP2 declaration 0x21f5d90
    void SetEmergencyType(const char * emergencyType);
    // XP2 declaration 0x21f5dd0
    void SetGoalText(const char * goalText);
    // XP2 declaration 0x21f5e10
    void SetGoalTrigger(const char * goalTrigger);
    // XP2 declaration 0x21f5e50
    void SetMemberRequirementSet(const char * memberRequirementSet);
    // XP2 declaration 0x21f5eb0
    void SetName(const char * name);
    // XP2 declaration 0x21f5ed0
    void SetTargetRequirementSet(const char * targetRequirementSet);
    // XP2 declaration 0x21f5f30
    void SetTrigger(const char * trigger);
    // XP2 declaration 0x2230ed0
    EmergencyAlliance();
    // XP2 declaration 0x2231000
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2231010
    void SetDuration(int32_t duration);
    // XP2 declaration 0x2231020
    void SetIsInformTarget(bool informTarget);
    // XP2 declaration 0x2231040
    void SetIsKillFriendship(bool killFriendship);
    // XP2 declaration 0x2231060
    void SetLockoutTime(int32_t lockoutTime);
    // XP2 declaration 0x2231070
    void SetIsOpenBorders(bool openBorders);
    // XP2 declaration 0x2231090
    void SetIsRemovesWarState(bool removesWarState);
    // XP2 declaration 0x22310b0
    void SetIsShareVis(bool shareVis);
    // XP2 declaration 0x22310d0
    void SetIsWarOnTarget(bool warOnTarget);
    // XP2 declaration 0x227b340
    // XP2 declaration 0x227b3c0
    virtual ~EmergencyAlliance();
    // XP2 declaration 0x228d1c0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x228ffb0
    void SetEffects(GameCore::Definition::EmergencyBuffReferenceCollection && effects);
    // XP2 declaration 0x22900d0
    void SetEmergencyTextBlock(const GameCore::Definition::EmergencyText * emergencyTextBlock);
    // XP2 declaration 0x2290160
    void SetGoalTextBlock(const GameCore::Definition::EmergencyGoalText * goalTextBlock);
    // XP2 declaration 0x2290450
    void SetRewards(GameCore::Definition::EmergencyRewardReferenceCollection && rewards);
    // XP2 declaration 0x22c55c0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231bb80
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x272ea30
    const GameCore::Definition::EmergencyText * GetEmergencyTextBlock() const;
    // XP2 declaration 0x272eaa0
    const GameCore::Definition::EmergencyGoalText * GetGoalTextBlock() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_EmergencyTextHash;  // 0x18
    uint32_t m_EmergencyTypeHash;  // 0x1c
    uint32_t m_GoalTextHash;  // 0x20
    uint32_t m_GoalTriggerHash;  // 0x24
    uint32_t m_TriggerHash;  // 0x28
    int32_t m_Duration;  // 0x2c
    int32_t m_LockoutTime;  // 0x30
    String::Basic m_EmergencyText;  // 0x38
    String::Basic m_EmergencyType;  // 0x40
    String::Basic m_GoalText;  // 0x48
    String::Basic m_GoalTrigger;  // 0x50
    String::Basic m_Name;  // 0x58
    String::Basic m_Trigger;  // 0x60
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_MemberRequirementSet;  // 0x68
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_TargetRequirementSet;  // 0x78
    bool m_InformTarget;  // 0x88
    bool m_KillFriendship;  // 0x88
    bool m_OpenBorders;  // 0x88
    bool m_RemovesWarState;  // 0x88
    bool m_ShareVis;  // 0x88
    bool m_WarOnTarget;  // 0x88
    GameCore::Definition::EmergencyBuffReferenceCollection m_Effects;  // 0x90
    const GameCore::Definition::EmergencyText * m_EmergencyTextBlock;  // 0xa8
    const GameCore::Definition::EmergencyGoalText * m_GoalTextBlock;  // 0xb0
    GameCore::Definition::EmergencyRewardReferenceCollection m_Rewards;  // 0xb8
};

} // namespace xp2::GameCore::Definition
