#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticStateTransition.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2096aa0
inline const DiplomaticState * DiplomaticStateTransition::GetTransitionStateReference() const { return m_TransitionStateReference; }

} // namespace GameCore::Definition
