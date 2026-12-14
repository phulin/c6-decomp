#pragma once

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"

namespace GameCore::Player {

class DistrictUnlockCivic {
public:
    // XP2 declaration 0x2ae45d0
    DistrictUnlockCivic();
    // XP2 declaration 0x2ae49d0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
private:
    GameCore::DistrictTypes m_eDistrict;  // 0x0
    GameCore::CivicTypes m_eCivic;  // 0x4
};

} // namespace GameCore::Player
