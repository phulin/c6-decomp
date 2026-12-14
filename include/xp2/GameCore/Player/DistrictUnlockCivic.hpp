#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Player {

class DistrictUnlockCivic {
public:
    // XP2 declaration 0x2ae45d0
    DistrictUnlockCivic();
    // XP2 declaration 0x2ae49d0
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
private:
    GameCore::DistrictTypes m_eDistrict;  // 0x0
    GameCore::CivicTypes m_eCivic;  // 0x4
};

} // namespace xp2::GameCore::Player
