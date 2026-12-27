#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "uint.hpp"

namespace GameCore::Player {

struct CityWarWeariness {
    uint m_cityID;
    int m_iAmenitiesLost;
    // XP2 declaration 0x2ab8cc0
    AutoVariableString toString() const;
};

} // namespace GameCore::Player
