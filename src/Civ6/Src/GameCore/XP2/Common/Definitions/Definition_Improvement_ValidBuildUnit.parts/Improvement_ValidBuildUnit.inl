#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidBuildUnit.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21d6910
inline const GameCore::Definition::Unit * Improvement_ValidBuildUnit::GetUnitReference() const { return m_UnitReference; }

} // namespace GameCore::Definition
