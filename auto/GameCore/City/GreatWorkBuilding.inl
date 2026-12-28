#pragma once
#include "GameCore/City/GreatWorkBuilding.hpp"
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
