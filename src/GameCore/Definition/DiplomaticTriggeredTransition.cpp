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

// XP2 pending 0x231b950
void DiplomaticTriggeredTransition::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231b950: ret
    */
    xp2::unimplemented(0x231b950);
}

} // namespace GameCore::Definition
