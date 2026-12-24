#pragma once

#include "GameCore/Definition/NamedDesertCivilization.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2df2a80
inline const GameCore::Definition::NamedDesert * NamedDesertCivilization::GetNamedDesertReference() const { return m_NamedDesertReference; }

} // namespace GameCore::Definition
