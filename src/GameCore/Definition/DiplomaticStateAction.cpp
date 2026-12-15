#include "GameCore/Definition/DiplomaticStateAction.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f35c0
void DiplomaticStateAction::SetTransitionToState(const char* transitionToState) {
    if (transitionToState) m_TransitionToState = transitionToState;
    else m_TransitionToState.reset();
}

// Linux XP2 RVA 0x222ce20
DiplomaticStateAction::DiplomaticStateAction() = default;

// Linux XP2 RVA 0x227a930
// Linux XP2 RVA 0x227a960
DiplomaticStateAction::~DiplomaticStateAction() = default;

// Linux XP2 RVA 0x231b8f0
void DiplomaticStateAction::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x228c2b0
    [[nodiscard]] std::int32_t DiplomaticStateAction::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x222ce60
    void DiplomaticStateAction::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22bfee0
    void DiplomaticStateAction::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2096bd0
    [[nodiscard]] bool DiplomaticStateAction::IsAiAllowed() const { return m_AiAllowed; }

    // Linux XP2 RVA 0x222ce70
    void DiplomaticStateAction::SetIsAiAllowed(bool aiAllowed) { m_AiAllowed = aiAllowed; }

    // Linux XP2 RVA 0x208c4e0
    [[nodiscard]] std::int32_t DiplomaticStateAction::GetCost() const { return m_Cost; }

    // Linux XP2 RVA 0x222ce80
    void DiplomaticStateAction::SetCost(std::int32_t cost) { m_Cost = cost; }

    // Linux XP2 RVA 0x222ce90
    void DiplomaticStateAction::SetDiplomaticActionType(std::int32_t diplomaticActionType) { m_DiplomaticActionType = diplomaticActionType; }

    // Linux XP2 RVA 0x222cea0
    void DiplomaticStateAction::SetStateType(std::int32_t stateType) { m_StateType = stateType; }

    // Linux XP2 RVA 0x222ceb0
    void DiplomaticStateAction::SetIsTeamOnly(bool teamOnly) { m_TeamOnly = teamOnly; }

    // Linux XP2 RVA 0x208c500
    [[nodiscard]] std::int32_t DiplomaticStateAction::GetWorth() const { return m_Worth; }

    // Linux XP2 RVA 0x222cec0
    void DiplomaticStateAction::SetWorth(std::int32_t worth) { m_Worth = worth; }

    // Linux XP2 RVA 0x228c980
    void DiplomaticStateAction::SetDiplomaticActionReference(const DiplomaticAction* diplomaticActionReference) { m_DiplomaticActionReference = diplomaticActionReference; }

    // Linux XP2 RVA 0x2096be0
    [[nodiscard]] const DiplomaticState* DiplomaticStateAction::GetTransitionStateReference() const { return m_TransitionStateReference; }

    // Linux XP2 RVA 0x228c9b0
    void DiplomaticStateAction::SetTransitionStateReference(const DiplomaticState* transitionStateReference) { m_TransitionStateReference = transitionStateReference; }

    // Linux XP2 RVA 0x208c4d0
    [[nodiscard]] const DiplomaticAction* DiplomaticStateAction::GetDiplomaticActionReference() const { return m_DiplomaticActionReference; }

    // Linux XP2 RVA 0x2ab7040
    [[nodiscard]] bool DiplomaticStateAction::IsTeamOnly() const { return m_TeamOnly; }

}
