#pragma once

#include "GameCore/Definition/NamedMountainCivilization.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2df2bb0
inline const GameCore::Definition::NamedMountain * NamedMountainCivilization::GetNamedMountainReference() const { return m_NamedMountainReference; }

} // namespace GameCore::Definition
