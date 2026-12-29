#pragma once

#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"

namespace GameCore::City {

// Linux XP2 RVA 0x271a250
inline const GameCore::City::Instance & Growth::GetCity() const {
    return *m_pCity;
}

} // namespace GameCore::City
