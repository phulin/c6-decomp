#pragma once

#include "GameCore/Player/Units.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x24254a0
inline uint Units::GetPeakUnits() const { return m_uiPeakUnits; }

// Linux XP2 RVA 0x20bd020
inline const GameCore::Player::Units::UnitList & Units::GetList() const {
    return m_kUnits;
}

} // namespace GameCore::Player
