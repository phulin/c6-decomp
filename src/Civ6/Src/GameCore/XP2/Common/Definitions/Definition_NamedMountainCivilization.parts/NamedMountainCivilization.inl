#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedMountainCivilization.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2df2bb0
inline const GameCore::Definition::NamedMountain * NamedMountainCivilization::GetNamedMountainReference() const { return m_NamedMountainReference; }

} // namespace GameCore::Definition
