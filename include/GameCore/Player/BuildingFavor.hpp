#pragma once

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"

namespace GameCore::Player {

class BuildingFavor {
public:
    // XP2 declaration 0x2a81900
    BuildingFavor();
    // XP2 declaration 0x2a81d60
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
private:
    GameCore::BuildingTypes m_eBuilding;  // 0x0
    int m_iFavorPerTurn;  // 0x4
};

} // namespace GameCore::Player
