#pragma once

#include "c6/auto_variable_string.hpp"
#include "xp2/types.hpp"

namespace GameCore::Player {

class CultureBombTrigger {
public:
    // XP2 declaration 0x2a81340
    CultureBombTrigger();
    // XP2 declaration 0x2a81b80
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
private:
    GameCore::BuildingTypes m_eBuilding;  // 0x0
    GameCore::DistrictTypes m_eDistrict;  // 0x4
    GameCore::ImprovementTypes m_eImprovement;  // 0x8
    bool m_bCapturesOwnedTerritory;  // 0xc
};

} // namespace GameCore::Player
