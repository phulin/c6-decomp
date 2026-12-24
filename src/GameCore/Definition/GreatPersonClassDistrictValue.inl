#pragma once

#include "GameCore/Definition/GreatPersonClass.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x20ddcd0
inline const GameCore::Definition::PseudoYield * GreatPersonClass::GetPseudoYieldReference() const { return m_PseudoYieldReference; }

} // namespace GameCore::Definition
