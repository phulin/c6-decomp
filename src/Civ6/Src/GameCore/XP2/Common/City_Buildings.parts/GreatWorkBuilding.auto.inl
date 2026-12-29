#pragma once
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
namespace GameCore::City {
inline GreatWorkBuilding::GreatWorkBuilding() {
    m_eBuilding = BuildingTypes::NO_BUILDING;
}
}
namespace GameCore::City {
inline GameCore::City::GreatWorkBuilding& GreatWorkBuilding::operator=(const GameCore::City::GreatWorkBuilding& rhs) {
    m_eBuilding = rhs.m_eBuilding;
    m_kSlots = rhs.m_kSlots;
    return *this;
}
}
