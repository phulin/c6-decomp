#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class EmergencyAlliance : public IProperties {
public:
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

};
}
