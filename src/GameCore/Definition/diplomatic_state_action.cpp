#include "GameCore/Definition/diplomatic_state_action.hpp"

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
