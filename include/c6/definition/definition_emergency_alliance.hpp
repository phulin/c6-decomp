#pragma once

#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class EmergencyAlliance : public IProperties {
public:
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_EmergencyTypeHash{};
    std::uint32_t m_GoalTriggerHash{};
    std::uint32_t m_TriggerHash{};
    std::int32_t m_Duration{};
    std::int32_t m_LockoutTime{};

    // Linux XP2 RVA 0x2038de0
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x272ebc0
    [[nodiscard]] std::int32_t GetDuration() const { return m_Duration; }
    // Linux XP2 RVA 0x203bb60
    [[nodiscard]] std::uint32_t GetEmergencyTypeHash() const { return m_EmergencyTypeHash; }
    // Linux XP2 RVA 0x21d6950
    [[nodiscard]] std::uint32_t GetGoalTriggerHash() const { return m_GoalTriggerHash; }
    // Linux XP2 RVA 0x2938c00
    [[nodiscard]] std::int32_t GetLockoutTime() const { return m_LockoutTime; }
    // Linux XP2 RVA 0x21d6960
    [[nodiscard]] std::uint32_t GetTriggerHash() const { return m_TriggerHash; }
    // Linux XP2 RVA 0x2159930
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_EmergencyTypeHash; }

#if 0 // XP2 scaffold
// GameCore::Definition::EmergencyAlliance
    // XP2 declaration 0x2230ed0
    EmergencyAlliance();
    // XP2 declaration 0x227b340
    // XP2 declaration 0x227b3c0
    virtual ~EmergencyAlliance();  // virtual slot 0
    // No separate body
    EmergencyAlliance(const GameCore::Definition::EmergencyAlliance &);
    // No separate body
    EmergencyAlliance(GameCore::Definition::EmergencyAlliance &&);
    // No separate body
    GameCore::Definition::EmergencyAlliance & operator=(const GameCore::Definition::EmergencyAlliance &);
    // No separate body
    GameCore::Definition::EmergencyAlliance & operator=(GameCore::Definition::EmergencyAlliance &&);
    // XP2 declaration 0x228d1c0
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2231000
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x22c55c0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x231bbb0  stock catalog-id
    const char * GetTypeName() const;
    // XP2 declaration 0x2231010
    void SetDuration(int32 duration);
    // No separate body
    const char * GetEmergencyText() const;
    // No separate body
    uint32 GetEmergencyTextHash() const;
    // XP2 declaration 0x21f5d50
    void SetEmergencyText(const char * emergencyText);
    // XP2 declaration 0x2938bf0  stock definition
    const char * GetEmergencyType() const;
    // XP2 declaration 0x21f5d90
    void SetEmergencyType(const char * emergencyType);
    // No separate body
    const char * GetGoalText() const;
    // No separate body
    uint32 GetGoalTextHash() const;
    // XP2 declaration 0x21f5dd0
    void SetGoalText(const char * goalText);
    // No separate body
    const char * GetGoalTrigger() const;
    // XP2 declaration 0x21f5e10
    void SetGoalTrigger(const char * goalTrigger);
    // No separate body
    bool IsInformTarget() const;
    // XP2 declaration 0x2231020
    void SetIsInformTarget(bool informTarget);
    // XP2 declaration 0x2938f40  stock definition
    bool IsKillFriendship() const;
    // XP2 declaration 0x2231040
    void SetIsKillFriendship(bool killFriendship);
    // XP2 declaration 0x2231060
    void SetLockoutTime(int32 lockoutTime);
    // XP2 declaration 0x2938eb0  stock definition
    const char * GetMemberRequirementSet() const;
    // XP2 declaration 0x21f5e50
    void SetMemberRequirementSet(const char * memberRequirementSet);
    // XP2 declaration 0x272ea20
    const char * GetName() const;
    // XP2 declaration 0x21f5eb0
    void SetName(const char * name);
    // XP2 declaration 0x2938f50  stock definition
    bool IsOpenBorders() const;
    // XP2 declaration 0x2231070
    void SetIsOpenBorders(bool openBorders);
    // XP2 declaration 0x2938f30  stock definition
    bool IsRemovesWarState() const;
    // XP2 declaration 0x2231090
    void SetIsRemovesWarState(bool removesWarState);
    // XP2 declaration 0x2938f60  stock definition
    bool IsShareVis() const;
    // XP2 declaration 0x22310b0
    void SetIsShareVis(bool shareVis);
    // XP2 declaration 0x2938d50  stock definition
    const char * GetTargetRequirementSet() const;
    // XP2 declaration 0x21f5ed0
    void SetTargetRequirementSet(const char * targetRequirementSet);
    // No separate body
    const char * GetTrigger() const;
    // XP2 declaration 0x21f5f30
    void SetTrigger(const char * trigger);
    // XP2 declaration 0x206dd40  stock definition
    bool IsWarOnTarget() const;
    // XP2 declaration 0x22310d0
    void SetIsWarOnTarget(bool warOnTarget);
    // XP2 declaration 0x272e8e0  stock definition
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
    // XP2 declaration 0x272e950  stock definition
    const GameCore::Definition::EmergencyRewardReferenceCollection & GetRewards() const;
    // XP2 declaration 0x2290450
    void SetRewards(GameCore::Definition::EmergencyRewardReferenceCollection && rewards);
    // XP2 declaration 0x231bb80
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_EmergencyTextHash;  // offset 0x18
    uint32 m_GoalTextHash;  // offset 0x20
    String::Basic m_EmergencyText;  // offset 0x38
    String::Basic m_EmergencyType;  // offset 0x40
    String::Basic m_GoalText;  // offset 0x48
    String::Basic m_GoalTrigger;  // offset 0x50
    String::Basic m_Name;  // offset 0x58
    String::Basic m_Trigger;  // offset 0x60
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_MemberRequirementSet;  // offset 0x68
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_TargetRequirementSet;  // offset 0x78
    bool m_InformTarget : 1;  // offset 0x88
    bool m_KillFriendship : 1;  // offset 0x88
    bool m_OpenBorders : 1;  // offset 0x88
    bool m_RemovesWarState : 1;  // offset 0x88
    bool m_ShareVis : 1;  // offset 0x88
    bool m_WarOnTarget : 1;  // offset 0x88
    GameCore::Definition::EmergencyBuffReferenceCollection m_Effects;  // offset 0x90
    const GameCore::Definition::EmergencyText * m_EmergencyTextBlock;  // offset 0xa8
    const GameCore::Definition::EmergencyGoalText * m_GoalTextBlock;  // offset 0xb0
    GameCore::Definition::EmergencyRewardReferenceCollection m_Rewards;  // offset 0xb8
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::EmergencyAllianceCollectionBuilder
namespace GameCore::Definition {
class EmergencyAllianceCollectionBuilder {
public:
    // XP2 declaration 0x21f5f70
    static GameCore::Definition::EmergencyAlliance * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f6210
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f6220
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::EmergencyAllianceEffectsPropertyBuilder
namespace GameCore::Definition {
class EmergencyAllianceEffectsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::EmergencyAllianceEffectsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyBuff> > {
public:
    // XP2 declaration 0x228fcb0
    static const char * GetPropertySql();
    // XP2 declaration 0x228fd60
    static void AssignProperty(GameCore::Definition::EmergencyAlliance * emergencyAlliance, GameCore::Definition::EmergencyBuffReferenceCollection && effects);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::EmergencyAllianceEmergencyTextBlockPropertyBuilder
namespace GameCore::Definition {
class EmergencyAllianceEmergencyTextBlockPropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::EmergencyAllianceEmergencyTextBlockPropertyBuilder> {
public:
    // XP2 declaration 0x2290050
    static const char * GetPropertySql();
    // XP2 declaration 0x22900b0
    static void AssignProperty(GameCore::Definition::EmergencyAlliance * emergencyAlliance, const GameCore::Definition::EmergencyText * emergencyTextBlock);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::EmergencyAllianceGoalTextBlockPropertyBuilder
namespace GameCore::Definition {
class EmergencyAllianceGoalTextBlockPropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::EmergencyAllianceGoalTextBlockPropertyBuilder> {
public:
    // XP2 declaration 0x22900e0
    static const char * GetPropertySql();
    // XP2 declaration 0x2290140
    static void AssignProperty(GameCore::Definition::EmergencyAlliance * emergencyAlliance, const GameCore::Definition::EmergencyGoalText * goalTextBlock);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::EmergencyAllianceRewardsPropertyBuilder
namespace GameCore::Definition {
class EmergencyAllianceRewardsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::EmergencyAllianceRewardsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyReward> > {
public:
    // XP2 declaration 0x2290170
    static const char * GetPropertySql();
    // XP2 declaration 0x2290200
    static void AssignProperty(GameCore::Definition::EmergencyAlliance * emergencyAlliance, GameCore::Definition::EmergencyRewardReferenceCollection && rewards);
};
}
#endif // XP2 scaffold
