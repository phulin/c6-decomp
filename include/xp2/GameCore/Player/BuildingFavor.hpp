#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Player {

class BuildingFavor {
public:
    // XP2 declaration 0x2a81900
    BuildingFavor();
    // XP2 declaration 0x2a81d60
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
private:
    GameCore::BuildingTypes m_eBuilding;  // 0x0
    int m_iFavorPerTurn;  // 0x4
};

} // namespace xp2::GameCore::Player
