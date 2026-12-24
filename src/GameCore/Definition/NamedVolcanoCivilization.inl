#pragma once

#include "GameCore/Definition/NamedVolcanoCivilization.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2dd9660
inline const GameCore::Definition::NamedVolcano * NamedVolcanoCivilization::GetNamedVolcanoReference() const { return m_NamedVolcanoReference; }

} // namespace GameCore::Definition
