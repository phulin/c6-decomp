#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "GameCore/BuildingTypes.hpp"
#include "GameCore/City/GreatWorkSlotArray.hpp"
#include "Types/Vector.hpp"

namespace GameCore::City {

class GreatWorkBuilding {
public:
    GameCore::BuildingTypes m_eBuilding;
    GameCore::City::GreatWorkSlotArray m_kSlots;
    // XP2 declaration 0x28634f0
    GreatWorkBuilding();
    // XP2 declaration 0x2863510
    GreatWorkBuilding(const GameCore::City::GreatWorkBuilding & rhs);
    // XP2 declaration 0x2863560
    GameCore::City::GreatWorkBuilding & operator=(const GameCore::City::GreatWorkBuilding & rhs);
    AutoVariableString toString() const;
};

} // namespace GameCore::City
