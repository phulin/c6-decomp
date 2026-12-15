#include "GameCore/Definition/DiplomaticTriggeredTransition.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2096d20
const char* DiplomaticTriggeredTransition::GetTransitionState() const {
    return m_TransitionState.c_str();
}

// Linux XP2 RVA 0x21f3cf0
void DiplomaticTriggeredTransition::SetCivilizationLevel(const char* civilizationLevel) {
    m_CivilizationLevel = civilizationLevel ? civilizationLevel : "";
}

// Linux XP2 RVA 0x21f3d10
void DiplomaticTriggeredTransition::SetOpponentCivilizationLevel(const char* opponentCivilizationLevel) {
    m_OpponentCivilizationLevel = opponentCivilizationLevel ? opponentCivilizationLevel : "";
}

// Linux XP2 RVA 0x21f3d30
void DiplomaticTriggeredTransition::SetTransitionState(const char* transitionState) {
    m_TransitionState = transitionState ? transitionState : "";
}

// Linux XP2 RVA 0x21f3d50
void DiplomaticTriggeredTransition::SetTriggerType(const char* triggerType) {
    m_TriggerType = triggerType ? triggerType : "";
}

// Linux XP2 RVA 0x222d580
DiplomaticTriggeredTransition::DiplomaticTriggeredTransition() = default;

// Linux XP2 RVA 0x227aa30
// Linux XP2 RVA 0x227aa70
DiplomaticTriggeredTransition::~DiplomaticTriggeredTransition() = default;

// Linux XP2 RVA 0x231b950
void DiplomaticTriggeredTransition::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x228cad0
    [[nodiscard]] std::int32_t DiplomaticTriggeredTransition::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x222d610
    void DiplomaticTriggeredTransition::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22c0cf0
    void DiplomaticTriggeredTransition::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2097210
    [[nodiscard]] const CivilizationLevel* DiplomaticTriggeredTransition::GetCivLevelReference() const { return m_CivLevelReference; }

    // Linux XP2 RVA 0x228caf0
    void DiplomaticTriggeredTransition::SetCivLevelReference(const CivilizationLevel* civLevelReference) { m_CivLevelReference = civLevelReference; }

    // Linux XP2 RVA 0x2097230
    [[nodiscard]] const CivilizationLevel* DiplomaticTriggeredTransition::GetOpponentCivLevelReference() const { return m_OpponentCivLevelReference; }

    // Linux XP2 RVA 0x228cb20
    void DiplomaticTriggeredTransition::SetOpponentCivLevelReference(const CivilizationLevel* opponentCivLevelReference) { m_OpponentCivLevelReference = opponentCivLevelReference; }

    // Linux XP2 RVA 0x2096d30
    [[nodiscard]] const DiplomaticState* DiplomaticTriggeredTransition::GetTransitionStateReference() const { return m_TransitionStateReference; }

    // Linux XP2 RVA 0x228cb50
    void DiplomaticTriggeredTransition::SetTransitionStateReference(const DiplomaticState* transitionStateReference) { m_TransitionStateReference = transitionStateReference; }

    // Linux XP2 RVA 0x2096d40
    [[nodiscard]] const DiplomaticTrigger* DiplomaticTriggeredTransition::GetTriggerReference() const { return m_TriggerReference; }

    // Linux XP2 RVA 0x228cbd0
    void DiplomaticTriggeredTransition::SetTriggerReference(const DiplomaticTrigger* triggerReference) { m_TriggerReference = triggerReference; }

}
