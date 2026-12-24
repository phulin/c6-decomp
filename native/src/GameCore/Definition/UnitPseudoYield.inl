#pragma once

#include "GameCore/Definition/Unit.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x1fe4c90
inline const GameCore::Definition::PseudoYield * Unit::GetPseudoYieldReference() const { return m_PseudoYieldReference; }

} // namespace GameCore::Definition
