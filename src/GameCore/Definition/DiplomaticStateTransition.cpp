#include "GameCore/Definition/DiplomaticStateTransition.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2096a90
const char* DiplomaticStateTransition::GetTransitionState() const {
    return m_TransitionState.c_str();
}

// Linux XP2 RVA 0x2096b50
const char* DiplomaticStateTransition::GetAllowTransitionCheck() const {
    return m_AllowTransitionCheck ? m_AllowTransitionCheck->c_str() : nullptr;
}

// Linux XP2 RVA 0x2096b90
const char* DiplomaticStateTransition::GetOnTransitionAction() const {
    return m_OnTransitionAction ? m_OnTransitionAction->c_str() : nullptr;
}

// Linux XP2 RVA 0x21f37b0
void DiplomaticStateTransition::SetAllowTransitionCheck(const char* allowTransitionCheck) {
    if (allowTransitionCheck) m_AllowTransitionCheck = allowTransitionCheck;
    else m_AllowTransitionCheck.reset();
    m_AllowTransitionCheckHash = allowTransitionCheck ? GameCore::Utilities::MakeHash(allowTransitionCheck) : 0;
}

// Linux XP2 RVA 0x21f3830
void DiplomaticStateTransition::SetBaseState(const char* baseState) {
    m_BaseState = baseState ? baseState : "";
}

// Linux XP2 RVA 0x21f3850
void DiplomaticStateTransition::SetOnTransitionAction(const char* onTransitionAction) {
    if (onTransitionAction) m_OnTransitionAction = onTransitionAction;
    else m_OnTransitionAction.reset();
    m_OnTransitionActionHash = onTransitionAction ? GameCore::Utilities::MakeHash(onTransitionAction) : 0;
}

// Linux XP2 RVA 0x21f38d0
void DiplomaticStateTransition::SetTransitionState(const char* transitionState) {
    m_TransitionState = transitionState ? transitionState : "";
}

// Linux XP2 RVA 0x222d0d0
DiplomaticStateTransition::DiplomaticStateTransition() = default;

// Linux XP2 RVA 0x227a980
// Linux XP2 RVA 0x227a9c0
DiplomaticStateTransition::~DiplomaticStateTransition() = default;

// Linux XP2 RVA 0x231b900
void DiplomaticStateTransition::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x228c630
    [[nodiscard]] std::int32_t DiplomaticStateTransition::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x222d190
    void DiplomaticStateTransition::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x20971e0
    [[nodiscard]] std::uint32_t DiplomaticStateTransition::GetCollectionIndex() const { return m_CollectionIndex; }

    // Linux XP2 RVA 0x22c01e0
    void DiplomaticStateTransition::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2096b80
    [[nodiscard]] std::uint32_t DiplomaticStateTransition::GetAllowTransitionCheckHash() const { return m_AllowTransitionCheckHash; }

    // Linux XP2 RVA 0x2096b00
    [[nodiscard]] std::optional<std::int32_t> DiplomaticStateTransition::GetAllowTransitionMax() const { return m_AllowTransitionMax; }

    // Linux XP2 RVA 0x222d1a0
    void DiplomaticStateTransition::SetAllowTransitionMax(const std::optional<std::int32_t>& allowTransitionMax) { m_AllowTransitionMax = allowTransitionMax; }

    // Linux XP2 RVA 0x2096b20
    [[nodiscard]] std::optional<std::int32_t> DiplomaticStateTransition::GetAllowTransitionMin() const { return m_AllowTransitionMin; }

    // Linux XP2 RVA 0x222d1b0
    void DiplomaticStateTransition::SetAllowTransitionMin(const std::optional<std::int32_t>& allowTransitionMin) { m_AllowTransitionMin = allowTransitionMin; }

    // Linux XP2 RVA 0x2096bc0
    [[nodiscard]] std::uint32_t DiplomaticStateTransition::GetOnTransitionActionHash() const { return m_OnTransitionActionHash; }

    // Linux XP2 RVA 0x2096ac0
    [[nodiscard]] std::optional<std::int32_t> DiplomaticStateTransition::GetRequireTransitionMax() const { return m_RequireTransitionMax; }

    // Linux XP2 RVA 0x222d1c0
    void DiplomaticStateTransition::SetRequireTransitionMax(const std::optional<std::int32_t>& requireTransitionMax) { m_RequireTransitionMax = requireTransitionMax; }

    // Linux XP2 RVA 0x2096ae0
    [[nodiscard]] std::optional<std::int32_t> DiplomaticStateTransition::GetRequireTransitionMin() const { return m_RequireTransitionMin; }

    // Linux XP2 RVA 0x222d1d0
    void DiplomaticStateTransition::SetRequireTransitionMin(const std::optional<std::int32_t>& requireTransitionMin) { m_RequireTransitionMin = requireTransitionMin; }

    // Linux XP2 RVA 0x2096b40
    [[nodiscard]] std::int32_t DiplomaticStateTransition::GetThrottleTurns() const { return m_ThrottleTurns; }

    // Linux XP2 RVA 0x222d1e0
    void DiplomaticStateTransition::SetThrottleTurns(std::int32_t throttleTurns) { m_ThrottleTurns = throttleTurns; }

    // Linux XP2 RVA 0x228ca00
    void DiplomaticStateTransition::SetBaseStateReference(const DiplomaticState* baseStateReference) { m_BaseStateReference = baseStateReference; }

    // Linux XP2 RVA 0x2096aa0
    [[nodiscard]] const DiplomaticState* DiplomaticStateTransition::GetTransitionStateReference() const { return m_TransitionStateReference; }

    // Linux XP2 RVA 0x228ca30
    void DiplomaticStateTransition::SetTransitionStateReference(const DiplomaticState* transitionStateReference) { m_TransitionStateReference = transitionStateReference; }

    [[nodiscard]] const DiplomaticState* DiplomaticStateTransition::base_state_reference() const { return m_BaseStateReference; }

}
