#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Player {

class DistrictCreateUnit {
public:
    // XP2 declaration 0x2ae4410
    DistrictCreateUnit();
    // XP2 declaration 0x2ae48b0
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
private:
    GameCore::DistrictTypes m_eDistrict;  // 0x0
    unsigned int m_eUnitTypeHash;  // 0x4
};

} // namespace xp2::GameCore::Player
