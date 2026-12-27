#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "GameCore/BuildingTypes.hpp"
#include "GameCore/DistrictTypes.hpp"
#include "GameCore/ImprovementTypes.hpp"

namespace GameCore::Player {

class CultureBombTrigger {
public:
    GameCore::BuildingTypes m_eBuilding;
    GameCore::DistrictTypes m_eDistrict;
    GameCore::ImprovementTypes m_eImprovement;
    bool m_bCapturesOwnedTerritory;
    // XP2 declaration 0x2a81340
    CultureBombTrigger();
    // XP2 declaration 0x2a81b80
    AutoVariableString toString() const;
};

} // namespace GameCore::Player
