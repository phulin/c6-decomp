#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiverCivilization.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2dea250
inline const GameCore::Definition::NamedRiver * NamedRiverCivilization::GetNamedRiverReference() const { return m_NamedRiverReference; }

} // namespace GameCore::Definition
