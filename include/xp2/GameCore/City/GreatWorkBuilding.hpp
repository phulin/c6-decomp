#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::City {

class GreatWorkBuilding {
public:
    // XP2 declaration 0x28634f0
    GreatWorkBuilding();
    // XP2 declaration 0x2863560
    GameCore::City::GreatWorkBuilding & operator=(const GameCore::City::GreatWorkBuilding & rhs);
    // XP2 declaration 0x2868c30
    ~GreatWorkBuilding();
private:
    GameCore::BuildingTypes m_eBuilding;  // 0x0
    GameCore::City::GreatWorkSlotArray m_kSlots;  // 0x8
};

} // namespace xp2::GameCore::City
