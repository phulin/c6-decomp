#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Player {

class CityWarWeariness {
public:
    // XP2 declaration 0x2ab8cc0
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
private:
    unsigned int m_cityID;  // 0x0
    int m_iAmenitiesLost;  // 0x4
};

} // namespace xp2::GameCore::Player
