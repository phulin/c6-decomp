#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x1fe4c90
inline const GameCore::Definition::PseudoYield * Unit::GetPseudoYieldReference() const { return m_PseudoYieldReference; }

} // namespace GameCore::Definition
