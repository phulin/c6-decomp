#pragma once

#include "GameCore/Definition/UnitOperation_XP2.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2d99a30
inline int32 UnitOperation_XP2::GetCO2Production() const {
    return m_CO2Production;
}

} // namespace GameCore::Definition
