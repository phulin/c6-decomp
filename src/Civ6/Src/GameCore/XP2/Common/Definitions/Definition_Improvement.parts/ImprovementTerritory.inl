#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x26d4490
inline bool Improvement::IsCanBuildOutsideTerritory() const {
    return m_CanBuildOutsideTerritory;
}

} // namespace GameCore::Definition
