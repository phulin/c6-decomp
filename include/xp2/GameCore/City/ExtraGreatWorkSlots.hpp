#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::City {

class ExtraGreatWorkSlots {
public:
    // XP2 declaration 0x28633e0
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
private:
    GameCore::BuildingTypes m_eBuilding;  // 0x0
    GameCore::GreatWorkSlotTypes m_eSlot;  // 0x4
    int m_iAmount;  // 0x8
};

} // namespace xp2::GameCore::City
