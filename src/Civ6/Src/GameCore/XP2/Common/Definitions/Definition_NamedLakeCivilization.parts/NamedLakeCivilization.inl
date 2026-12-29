#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedLakeCivilization.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2df2ce0
inline const GameCore::Definition::NamedLake * NamedLakeCivilization::GetNamedLakeReference() const { return m_NamedLakeReference; }

} // namespace GameCore::Definition
