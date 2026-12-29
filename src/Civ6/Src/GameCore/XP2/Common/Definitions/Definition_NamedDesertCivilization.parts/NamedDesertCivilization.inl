#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedDesertCivilization.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2df2a80
inline const GameCore::Definition::NamedDesert * NamedDesertCivilization::GetNamedDesertReference() const { return m_NamedDesertReference; }

} // namespace GameCore::Definition
