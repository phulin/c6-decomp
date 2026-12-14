#pragma once

#include "c6/auto_variable_string.hpp"
#include "xp2/types.hpp"

namespace GameCore::Player {

class CityWarWeariness {
public:
    // XP2 declaration 0x2ab8cc0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
private:
    unsigned int m_cityID;  // 0x0
    int m_iAmenitiesLost;  // 0x4
};

} // namespace GameCore::Player
