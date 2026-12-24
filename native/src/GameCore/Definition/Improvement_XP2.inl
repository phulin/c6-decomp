#pragma once

#include "GameCore/Definition/Improvement_XP2.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2a3e000
inline bool Improvement_XP2::IsBuildOnAdjacentPlot() const {
    return m_BuildOnAdjacentPlot;
}

} // namespace GameCore::Definition
