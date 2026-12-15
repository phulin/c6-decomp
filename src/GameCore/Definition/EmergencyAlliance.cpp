#include "GameCore/Definition/EmergencyAlliance.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f5d50
void EmergencyAlliance::SetEmergencyText(const char* emergencyText) {
    m_EmergencyText = emergencyText ? emergencyText : "";
    m_EmergencyTextHash = emergencyText ? GameCore::Utilities::MakeHash(emergencyText) : 0;
}

// Linux XP2 RVA 0x21f5d90
void EmergencyAlliance::SetEmergencyType(const char* emergencyType) {
    m_EmergencyType = emergencyType ? emergencyType : "";
    m_EmergencyTypeHash = emergencyType ? GameCore::Utilities::MakeHash(emergencyType) : 0;
}

// Linux XP2 RVA 0x21f5dd0
void EmergencyAlliance::SetGoalText(const char* goalText) {
    m_GoalText = goalText ? goalText : "";
    m_GoalTextHash = goalText ? GameCore::Utilities::MakeHash(goalText) : 0;
}

// Linux XP2 RVA 0x21f5e10
void EmergencyAlliance::SetGoalTrigger(const char* goalTrigger) {
    m_GoalTrigger = goalTrigger ? goalTrigger : "";
    m_GoalTriggerHash = goalTrigger ? GameCore::Utilities::MakeHash(goalTrigger) : 0;
}

// Linux XP2 RVA 0x21f5e50
void EmergencyAlliance::SetMemberRequirementSet(const char* memberRequirementSet) {
    if (memberRequirementSet) m_MemberRequirementSet = memberRequirementSet;
    else m_MemberRequirementSet.reset();
}

// Linux XP2 RVA 0x21f5eb0
void EmergencyAlliance::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x21f5ed0
void EmergencyAlliance::SetTargetRequirementSet(const char* targetRequirementSet) {
    if (targetRequirementSet) m_TargetRequirementSet = targetRequirementSet;
    else m_TargetRequirementSet.reset();
}

// Linux XP2 RVA 0x21f5f30
void EmergencyAlliance::SetTrigger(const char* trigger) {
    m_Trigger = trigger ? trigger : "";
    m_TriggerHash = trigger ? GameCore::Utilities::MakeHash(trigger) : 0;
}

// Linux XP2 RVA 0x2230ed0
EmergencyAlliance::EmergencyAlliance() = default;

// Linux XP2 RVA 0x227b340
// Linux XP2 RVA 0x227b3c0
EmergencyAlliance::~EmergencyAlliance() = default;

// Linux XP2 RVA 0x231bb80
void EmergencyAlliance::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x228d1c0
    [[nodiscard]] std::int32_t EmergencyAlliance::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x2231000
    void EmergencyAlliance::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22c55c0
    void EmergencyAlliance::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2231010
    void EmergencyAlliance::SetDuration(std::int32_t duration) { m_Duration = duration; }

    // Linux XP2 RVA 0x2231020
    void EmergencyAlliance::SetIsInformTarget(bool informTarget) { m_InformTarget = informTarget; }

    // Linux XP2 RVA 0x2231040
    void EmergencyAlliance::SetIsKillFriendship(bool killFriendship) { m_KillFriendship = killFriendship; }

    // Linux XP2 RVA 0x2231060
    void EmergencyAlliance::SetLockoutTime(std::int32_t lockoutTime) { m_LockoutTime = lockoutTime; }

    // Linux XP2 RVA 0x2231070
    void EmergencyAlliance::SetIsOpenBorders(bool openBorders) { m_OpenBorders = openBorders; }

    // Linux XP2 RVA 0x2231090
    void EmergencyAlliance::SetIsRemovesWarState(bool removesWarState) { m_RemovesWarState = removesWarState; }

    // Linux XP2 RVA 0x22310b0
    void EmergencyAlliance::SetIsShareVis(bool shareVis) { m_ShareVis = shareVis; }

    // Linux XP2 RVA 0x22310d0
    void EmergencyAlliance::SetIsWarOnTarget(bool warOnTarget) { m_WarOnTarget = warOnTarget; }

    // Linux XP2 RVA 0x228ffb0
    void EmergencyAlliance::SetEffects(EmergencyBuffReferenceCollection&& effects) { m_Effects = std::move(effects); }

    // Linux XP2 RVA 0x272ea30
    [[nodiscard]] const EmergencyText* EmergencyAlliance::GetEmergencyTextBlock() const { return m_EmergencyTextBlock; }

    // Linux XP2 RVA 0x22900d0
    void EmergencyAlliance::SetEmergencyTextBlock(const EmergencyText* emergencyTextBlock) { m_EmergencyTextBlock = emergencyTextBlock; }

    // Linux XP2 RVA 0x272eaa0
    [[nodiscard]] const EmergencyGoalText* EmergencyAlliance::GetGoalTextBlock() const { return m_GoalTextBlock; }

    // Linux XP2 RVA 0x2290160
    void EmergencyAlliance::SetGoalTextBlock(const EmergencyGoalText* goalTextBlock) { m_GoalTextBlock = goalTextBlock; }

    // Linux XP2 RVA 0x2290450
    void EmergencyAlliance::SetRewards(EmergencyRewardReferenceCollection&& rewards) { m_Rewards = std::move(rewards); }

    // Linux XP2 RVA 0x272e8e0
    [[nodiscard]] const DefinitionReferenceCollection<EmergencyBuff>& EmergencyAlliance::GetEffects() const { return m_Effects; }

    // Linux XP2 RVA 0x2938bf0
    [[nodiscard]] const char* EmergencyAlliance::GetEmergencyType() const { return m_EmergencyType.c_str(); }

    // Linux XP2 RVA 0x2938eb0
    [[nodiscard]] const char* EmergencyAlliance::GetMemberRequirementSet() const { return m_MemberRequirementSet ? m_MemberRequirementSet->c_str() : nullptr; }

    // Linux XP2 RVA 0x272ea20
    [[nodiscard]] const char* EmergencyAlliance::GetName() const { return m_Name.c_str(); }

    // Linux XP2 RVA 0x272e950
    [[nodiscard]] const DefinitionReferenceCollection<EmergencyReward>& EmergencyAlliance::GetRewards() const { return m_Rewards; }

    // Linux XP2 RVA 0x2938d50
    [[nodiscard]] const char* EmergencyAlliance::GetTargetRequirementSet() const { return m_TargetRequirementSet ? m_TargetRequirementSet->c_str() : nullptr; }

    // Linux XP2 RVA 0x231bbb0
    [[nodiscard]] const char* EmergencyAlliance::GetTypeName() const { return m_EmergencyType.c_str(); }

    // Linux XP2 RVA 0x2938f40
    [[nodiscard]] bool EmergencyAlliance::IsKillFriendship() const { return m_KillFriendship; }

    // Linux XP2 RVA 0x2938f50
    [[nodiscard]] bool EmergencyAlliance::IsOpenBorders() const { return m_OpenBorders; }

    // Linux XP2 RVA 0x2938f30
    [[nodiscard]] bool EmergencyAlliance::IsRemovesWarState() const { return m_RemovesWarState; }

    // Linux XP2 RVA 0x2938f60
    [[nodiscard]] bool EmergencyAlliance::IsShareVis() const { return m_ShareVis; }

    // Linux XP2 RVA 0x206dd40
    [[nodiscard]] bool EmergencyAlliance::IsWarOnTarget() const { return m_WarOnTarget; }

    // Linux XP2 RVA 0x2038de0
    [[nodiscard]] std::uint32_t EmergencyAlliance::GetCollectionIndex() const { return m_CollectionIndex; }

    // Linux XP2 RVA 0x272ebc0
    [[nodiscard]] std::int32_t EmergencyAlliance::GetDuration() const { return m_Duration; }

    // Linux XP2 RVA 0x203bb60
    [[nodiscard]] std::uint32_t EmergencyAlliance::GetEmergencyTypeHash() const { return m_EmergencyTypeHash; }

    // Linux XP2 RVA 0x21d6950
    [[nodiscard]] std::uint32_t EmergencyAlliance::GetGoalTriggerHash() const { return m_GoalTriggerHash; }

    // Linux XP2 RVA 0x2938c00
    [[nodiscard]] std::int32_t EmergencyAlliance::GetLockoutTime() const { return m_LockoutTime; }

    // Linux XP2 RVA 0x21d6960
    [[nodiscard]] std::uint32_t EmergencyAlliance::GetTriggerHash() const { return m_TriggerHash; }

    // Linux XP2 RVA 0x2159930
    [[nodiscard]] std::uint32_t EmergencyAlliance::GetTypeHash() const { return m_EmergencyTypeHash; }

}
