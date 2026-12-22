#pragma once

#include "GameCore/City/Power.hpp"

namespace GameCore::City {

// Linux XP2 RVA 0x28c0140
inline int Power::GetModifiedFreePower() const {
    return m_iModifiedFreePower;
}

} // namespace GameCore::City
