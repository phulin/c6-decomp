#pragma once

#include "GameCore/Definition/NamedLakeCivilization.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2df2ce0
inline const GameCore::Definition::NamedLake * NamedLakeCivilization::GetNamedLakeReference() const { return m_NamedLakeReference; }

} // namespace GameCore::Definition
