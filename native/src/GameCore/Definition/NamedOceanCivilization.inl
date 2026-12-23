#pragma once

#include "GameCore/Definition/NamedOceanCivilization.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2df2e20
inline const GameCore::Definition::NamedOcean * NamedOceanCivilization::GetNamedOceanReference() const { return m_NamedOceanReference; }

} // namespace GameCore::Definition
