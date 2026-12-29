#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_XP2.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2a3e000
inline bool Improvement_XP2::IsBuildOnAdjacentPlot() const {
    return m_BuildOnAdjacentPlot;
}

} // namespace GameCore::Definition
