#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "GameCore/BuildingTypes.hpp"
#include "GameCore/YieldTypes.hpp"

namespace GameCore::City {

struct BuildingYieldModifier {
    GameCore::BuildingTypes m_eBuilding;
    GameCore::YieldTypes m_eYield;
    int m_iModifier;
    // XP2 declaration 0x2863320
    AutoVariableString toString() const;
};

} // namespace GameCore::City
