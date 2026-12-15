#pragma once

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"

namespace GameCore::Player {

class CultureBombTrigger {
public:
    CultureBombTrigger();
    // XP2 declaration 0x2a81b80
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;

    bool operator==(const CultureBombTrigger&) const = default;

    GameCore::BuildingTypes m_eBuilding;  // 0x0
    GameCore::DistrictTypes m_eDistrict;  // 0x4
    GameCore::ImprovementTypes m_eImprovement;  // 0x8
    bool m_bCapturesOwnedTerritory;  // 0xc
};

} // namespace GameCore::Player
