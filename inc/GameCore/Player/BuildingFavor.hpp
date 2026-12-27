#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "GameCore/BuildingTypes.hpp"

namespace GameCore::Player {

class BuildingFavor {
public:
    GameCore::BuildingTypes m_eBuilding;
    int m_iFavorPerTurn;
    // XP2 declaration 0x2a81900
    BuildingFavor();
    // XP2 declaration 0x2a81d60
    AutoVariableString toString() const;
};

} // namespace GameCore::Player
