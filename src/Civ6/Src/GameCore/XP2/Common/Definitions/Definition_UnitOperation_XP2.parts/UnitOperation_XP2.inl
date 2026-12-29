#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation_XP2.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2d99a30
inline int32 UnitOperation_XP2::GetCO2Production() const {
    return m_CO2Production;
}

} // namespace GameCore::Definition
