#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x20ddcd0
inline const GameCore::Definition::PseudoYield * GreatPersonClass::GetPseudoYieldReference() const { return m_PseudoYieldReference; }

} // namespace GameCore::Definition
