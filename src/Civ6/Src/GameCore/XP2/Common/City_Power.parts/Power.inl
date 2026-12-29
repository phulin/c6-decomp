#pragma once

#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"

namespace GameCore::City {

// Linux XP2 RVA 0x28c0140
inline int Power::GetModifiedFreePower() const {
    return m_iModifiedFreePower;
}

} // namespace GameCore::City
