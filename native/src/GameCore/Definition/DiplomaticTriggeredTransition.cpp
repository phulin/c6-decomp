#include "String/BasicT.inl"
#include "GameCore/Definition/DiplomaticTriggeredTransition.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/CivilizationLevel.hpp"
#include "GameCore/Definition/DiplomaticState.hpp"
#include "GameCore/Definition/DiplomaticTrigger.hpp"

// Linux XP2 RVA 0x222d610
void GameCore::Definition::DiplomaticTriggeredTransition::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x228cad0
int32 GameCore::Definition::DiplomaticTriggeredTransition::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22c0cf0
void GameCore::Definition::DiplomaticTriggeredTransition::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2096d20
const char * DiplomaticTriggeredTransition::GetTransitionState() const {
    return m_TransitionState.c_str();
}

// Linux XP2 RVA 0x2096d30
const GameCore::Definition::DiplomaticState * DiplomaticTriggeredTransition::GetTransitionStateReference() const { return m_TransitionStateReference; }

// Linux XP2 RVA 0x2096d40
const GameCore::Definition::DiplomaticTrigger * DiplomaticTriggeredTransition::GetTriggerReference() const { return m_TriggerReference; }

// Linux XP2 RVA 0x2097210
const GameCore::Definition::CivilizationLevel * DiplomaticTriggeredTransition::GetCivLevelReference() const { return m_CivLevelReference; }

// Linux XP2 RVA 0x2097230
const GameCore::Definition::CivilizationLevel * DiplomaticTriggeredTransition::GetOpponentCivLevelReference() const { return m_OpponentCivLevelReference; }

// Linux XP2 RVA 0x21f3cf0
void DiplomaticTriggeredTransition::SetCivilizationLevel(const char * civilizationLevel) {
    if (civilizationLevel) {
        m_CivilizationLevel = civilizationLevel;
    } else {
        m_CivilizationLevel.Empty();
    }
}

// Linux XP2 RVA 0x21f3d10
void DiplomaticTriggeredTransition::SetOpponentCivilizationLevel(const char * opponentCivilizationLevel) {
    if (opponentCivilizationLevel) {
        m_OpponentCivilizationLevel = opponentCivilizationLevel;
    } else {
        m_OpponentCivilizationLevel.Empty();
    }
}

// Linux XP2 RVA 0x21f3d30
void DiplomaticTriggeredTransition::SetTransitionState(const char * transitionState) {
    if (transitionState) {
        m_TransitionState = transitionState;
    } else {
        m_TransitionState.Empty();
    }
}

// Linux XP2 RVA 0x21f3d50
void DiplomaticTriggeredTransition::SetTriggerType(const char * triggerType) {
    if (triggerType) {
        m_TriggerType = triggerType;
    } else {
        m_TriggerType.Empty();
    }
}

// Linux XP2 RVA 0x228caf0
void DiplomaticTriggeredTransition::SetCivLevelReference(const GameCore::Definition::CivilizationLevel * civLevelReference) { m_CivLevelReference = civLevelReference; }

// Linux XP2 RVA 0x228cb20
void DiplomaticTriggeredTransition::SetOpponentCivLevelReference(const GameCore::Definition::CivilizationLevel * opponentCivLevelReference) { m_OpponentCivLevelReference = opponentCivLevelReference; }

// Linux XP2 RVA 0x228cb50
void DiplomaticTriggeredTransition::SetTransitionStateReference(const GameCore::Definition::DiplomaticState * transitionStateReference) { m_TransitionStateReference = transitionStateReference; }

// Linux XP2 RVA 0x228cbd0
void DiplomaticTriggeredTransition::SetTriggerReference(const GameCore::Definition::DiplomaticTrigger * triggerReference) { m_TriggerReference = triggerReference; }

// Linux XP2 RVA 0x231b950
void DiplomaticTriggeredTransition::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x222d580
DiplomaticTriggeredTransition::DiplomaticTriggeredTransition() = default;

// Linux XP2 RVA 0x227aa30
// Linux XP2 RVA 0x227aa70
DiplomaticTriggeredTransition::~DiplomaticTriggeredTransition() = default;

} // namespace GameCore::Definition
