#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedSeaCivilization.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2df2f60
inline const GameCore::Definition::NamedSea * NamedSeaCivilization::GetNamedSeaReference() const { return m_NamedSeaReference; }

} // namespace GameCore::Definition
