#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class EmergencyAlliance : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_EmergencyTextHash{};
    std::uint32_t m_EmergencyTypeHash{};
    std::uint32_t m_GoalTextHash{};
    std::uint32_t m_GoalTriggerHash{};
    std::uint32_t m_TriggerHash{};
    std::int32_t m_Duration{};
    std::int32_t m_LockoutTime{};
    std::string m_EmergencyText{};
    std::string m_EmergencyType{};
    std::string m_GoalText{};
    std::string m_GoalTrigger{};
    std::string m_Name{};
    std::string m_Trigger{};
    std::optional<std::string> m_MemberRequirementSet{};
    std::optional<std::string> m_TargetRequirementSet{};
    bool m_InformTarget{};
    bool m_KillFriendship{};
    bool m_OpenBorders{};
    bool m_RemovesWarState{};
    bool m_ShareVis{};
    bool m_WarOnTarget{};
    DefinitionReferenceCollection<EmergencyBuff> m_Effects{};
    const EmergencyText* m_EmergencyTextBlock{};
    const EmergencyGoalText* m_GoalTextBlock{};
    DefinitionReferenceCollection<EmergencyReward> m_Rewards{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetDuration(std::int32_t duration);
    void SetIsInformTarget(bool informTarget);
    void SetIsKillFriendship(bool killFriendship);
    void SetLockoutTime(std::int32_t lockoutTime);
    void SetIsOpenBorders(bool openBorders);
    void SetIsRemovesWarState(bool removesWarState);
    void SetIsShareVis(bool shareVis);
    void SetIsWarOnTarget(bool warOnTarget);
    void SetEffects(EmergencyBuffReferenceCollection&& effects);
    [[nodiscard]] const EmergencyText* GetEmergencyTextBlock() const;
    void SetEmergencyTextBlock(const EmergencyText* emergencyTextBlock);
    [[nodiscard]] const EmergencyGoalText* GetGoalTextBlock() const;
    void SetGoalTextBlock(const EmergencyGoalText* goalTextBlock);
    void SetRewards(EmergencyRewardReferenceCollection&& rewards);

    [[nodiscard]] const DefinitionReferenceCollection<EmergencyBuff>& GetEffects() const;
    [[nodiscard]] const char* GetEmergencyType() const;
    [[nodiscard]] const char* GetMemberRequirementSet() const;
    [[nodiscard]] const char* GetName() const;
    [[nodiscard]] const DefinitionReferenceCollection<EmergencyReward>& GetRewards() const;
    [[nodiscard]] const char* GetTargetRequirementSet() const;
    [[nodiscard]] const char* GetTypeName() const;
    [[nodiscard]] bool IsKillFriendship() const;
    [[nodiscard]] bool IsOpenBorders() const;
    [[nodiscard]] bool IsRemovesWarState() const;
    [[nodiscard]] bool IsShareVis() const;
    [[nodiscard]] bool IsWarOnTarget() const;

    [[nodiscard]] std::uint32_t GetCollectionIndex() const;
    [[nodiscard]] std::int32_t GetDuration() const;
    [[nodiscard]] std::uint32_t GetEmergencyTypeHash() const;
    [[nodiscard]] std::uint32_t GetGoalTriggerHash() const;
    [[nodiscard]] std::int32_t GetLockoutTime() const;
    [[nodiscard]] std::uint32_t GetTriggerHash() const;
    [[nodiscard]] std::uint32_t GetTypeHash() const;

    void SetEmergencyText(const char * emergencyText);
    void SetEmergencyType(const char * emergencyType);
    void SetGoalText(const char * goalText);
    void SetGoalTrigger(const char * goalTrigger);
    void SetMemberRequirementSet(const char * memberRequirementSet);
    void SetName(const char * name);
    void SetTargetRequirementSet(const char * targetRequirementSet);
    void SetTrigger(const char * trigger);
    EmergencyAlliance();
    ~EmergencyAlliance() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
};
}
