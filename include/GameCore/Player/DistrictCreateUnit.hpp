#pragma once

#include "c6/auto_variable_string.hpp"
#include "xp2/types.hpp"

namespace GameCore::Player {

class DistrictCreateUnit {
public:
    // XP2 declaration 0x2ae4410
    DistrictCreateUnit();
    // XP2 declaration 0x2ae48b0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
private:
    GameCore::DistrictTypes m_eDistrict;  // 0x0
    unsigned int m_eUnitTypeHash;  // 0x4
};

} // namespace GameCore::Player
