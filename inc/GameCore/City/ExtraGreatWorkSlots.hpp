#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "GameCore/BuildingTypes.hpp"
#include "GameCore/GreatWorkSlotTypes.hpp"

namespace GameCore::City {

struct ExtraGreatWorkSlots {
    GameCore::BuildingTypes m_eBuilding;
    GameCore::GreatWorkSlotTypes m_eSlot;
    int m_iAmount;
    // XP2 declaration 0x28633e0
    AutoVariableString toString() const;
};

} // namespace GameCore::City
