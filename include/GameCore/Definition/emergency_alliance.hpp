#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class EmergencyAlliance : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    bool m_InformTarget{};
    const EmergencyText* m_EmergencyTextBlock{};
    const EmergencyGoalText* m_GoalTextBlock{};

    // Linux XP2 RVA 0x228d1c0
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x2231000
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22c55c0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2231010
    void SetDuration(std::int32_t duration) { m_Duration = duration; }
    // Linux XP2 RVA 0x2231020
    void SetIsInformTarget(bool informTarget) { m_InformTarget = informTarget; }
    // Linux XP2 RVA 0x2231040
    void SetIsKillFriendship(bool killFriendship) { m_KillFriendship = killFriendship; }
    // Linux XP2 RVA 0x2231060
    void SetLockoutTime(std::int32_t lockoutTime) { m_LockoutTime = lockoutTime; }
    // Linux XP2 RVA 0x2231070
    void SetIsOpenBorders(bool openBorders) { m_OpenBorders = openBorders; }
    // Linux XP2 RVA 0x2231090
    void SetIsRemovesWarState(bool removesWarState) { m_RemovesWarState = removesWarState; }
    // Linux XP2 RVA 0x22310b0
    void SetIsShareVis(bool shareVis) { m_ShareVis = shareVis; }
    // Linux XP2 RVA 0x22310d0
    void SetIsWarOnTarget(bool warOnTarget) { m_WarOnTarget = warOnTarget; }
    // Linux XP2 RVA 0x228ffb0
    void SetEffects(EmergencyBuffReferenceCollection&& effects) { m_Effects = std::move(effects); }
    // Linux XP2 RVA 0x272ea30
    [[nodiscard]] const EmergencyText* GetEmergencyTextBlock() const { return m_EmergencyTextBlock; }
    // Linux XP2 RVA 0x22900d0
    void SetEmergencyTextBlock(const EmergencyText* emergencyTextBlock) { m_EmergencyTextBlock = emergencyTextBlock; }
    // Linux XP2 RVA 0x272eaa0
    [[nodiscard]] const EmergencyGoalText* GetGoalTextBlock() const { return m_GoalTextBlock; }
    // Linux XP2 RVA 0x2290160
    void SetGoalTextBlock(const EmergencyGoalText* goalTextBlock) { m_GoalTextBlock = goalTextBlock; }
    // Linux XP2 RVA 0x2290450
    void SetRewards(EmergencyRewardReferenceCollection&& rewards) { m_Rewards = std::move(rewards); }

    std::string m_EmergencyType{};
    std::string m_Name{};
    std::optional<std::string> m_MemberRequirementSet{};
    std::optional<std::string> m_TargetRequirementSet{};
    bool m_WarOnTarget{};
    bool m_RemovesWarState{};
    bool m_KillFriendship{};
    bool m_OpenBorders{};
    bool m_ShareVis{};
    DefinitionReferenceCollection<EmergencyBuff> m_Effects{};
    DefinitionReferenceCollection<EmergencyReward> m_Rewards{};

    // Linux XP2 RVA 0x272e8e0
    [[nodiscard]] const DefinitionReferenceCollection<EmergencyBuff>& GetEffects() const { return m_Effects; }
    // Linux XP2 RVA 0x2938bf0
    [[nodiscard]] const char* GetEmergencyType() const { return m_EmergencyType.c_str(); }
    // Linux XP2 RVA 0x2938eb0
    [[nodiscard]] const char* GetMemberRequirementSet() const { return m_MemberRequirementSet ? m_MemberRequirementSet->c_str() : nullptr; }
    // Linux XP2 RVA 0x272ea20
    [[nodiscard]] const char* GetName() const { return m_Name.c_str(); }
    // Linux XP2 RVA 0x272e950
    [[nodiscard]] const DefinitionReferenceCollection<EmergencyReward>& GetRewards() const { return m_Rewards; }
    // Linux XP2 RVA 0x2938d50
    [[nodiscard]] const char* GetTargetRequirementSet() const { return m_TargetRequirementSet ? m_TargetRequirementSet->c_str() : nullptr; }
    // Linux XP2 RVA 0x231bbb0
    [[nodiscard]] const char* GetTypeName() const { return m_EmergencyType.c_str(); }
    // Linux XP2 RVA 0x2938f40
    [[nodiscard]] bool IsKillFriendship() const { return m_KillFriendship; }
    // Linux XP2 RVA 0x2938f50
    [[nodiscard]] bool IsOpenBorders() const { return m_OpenBorders; }
    // Linux XP2 RVA 0x2938f30
    [[nodiscard]] bool IsRemovesWarState() const { return m_RemovesWarState; }
    // Linux XP2 RVA 0x2938f60
    [[nodiscard]] bool IsShareVis() const { return m_ShareVis; }
    // Linux XP2 RVA 0x206dd40
    [[nodiscard]] bool IsWarOnTarget() const { return m_WarOnTarget; }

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
    static void Construct();
    // XP2 declaration 0x227b340
    // XP2 declaration 0x227b3c0
    void Destruct();
    // XP2 declaration 0x231bb80
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
};
}
