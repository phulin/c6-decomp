#pragma once

#include "GameCore/Definition/DiplomaticState.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2096c70
inline const DiplomaticStateActionReferenceCollection & DiplomaticState::GetTransitionActionCollection() const {
    return m_TransitionActionCollection;
}

// Linux XP2 RVA 0x208c4a0
inline const DiplomaticStateActionReferenceCollection & DiplomaticState::GetValidActions() const {
    return m_ValidActions;
}

} // namespace GameCore::Definition
