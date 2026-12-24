#pragma once

#include "GameCore/Definition/DiplomaticStateTransition.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2096aa0
inline const DiplomaticState * DiplomaticStateTransition::GetTransitionStateReference() const { return m_TransitionStateReference; }

} // namespace GameCore::Definition
