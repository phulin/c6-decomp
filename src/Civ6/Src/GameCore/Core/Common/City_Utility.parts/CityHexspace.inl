#pragma once

#include "Civ6/Src/GameCore/Core/Common/City_Utility.h"

namespace GameCore::City {

// Linux XP2 RVA 0x1fe6e30
inline uint CityHexspace::ComputePlotsFromRadius(int iRadius) {
    if (iRadius == 0) return 1;
    if (iRadius > 0) return 6u * iRadius + ComputePlotsFromRadius(iRadius - 1);
    return 0;
}

} // namespace GameCore::City
