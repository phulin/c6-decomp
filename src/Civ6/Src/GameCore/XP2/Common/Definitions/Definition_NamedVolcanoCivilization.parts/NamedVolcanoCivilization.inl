#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedVolcanoCivilization.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2dd9660
inline const GameCore::Definition::NamedVolcano * NamedVolcanoCivilization::GetNamedVolcanoReference() const { return m_NamedVolcanoReference; }

} // namespace GameCore::Definition
