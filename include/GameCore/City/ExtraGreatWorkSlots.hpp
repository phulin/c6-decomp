#pragma once

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"

namespace GameCore::City {

class ExtraGreatWorkSlots {
public:
    // XP2 declaration 0x28633e0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
private:
    GameCore::BuildingTypes m_eBuilding;  // 0x0
    GameCore::GreatWorkSlotTypes m_eSlot;  // 0x4
    int m_iAmount;  // 0x8
};

} // namespace GameCore::City
