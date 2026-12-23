#pragma once

#include "GameCore/Player/Units.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x24254a0
inline uint Units::GetPeakUnits() const { return m_uiPeakUnits; }

} // namespace GameCore::Player
