#pragma once

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"

namespace GameCore::Player {

class DistrictUnlockTech {
public:
    // XP2 declaration 0x2ae4630
    DistrictUnlockTech();
    // XP2 declaration 0x2ae4970
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
private:
    GameCore::DistrictTypes m_eDistrict;  // 0x0
    GameCore::TechTypes m_eTechnology;  // 0x4
};

} // namespace GameCore::Player
