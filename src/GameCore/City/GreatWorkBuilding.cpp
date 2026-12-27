#include "GameCore/City/GreatWorkBuilding.hpp"
#include "GameCore/City/GreatWorkSlot.hpp"
#include "Types/Vector.inl"
#include "au/GameCore/City/GreatWorkBuilding.cpp.h"

namespace GameCore::City {

// Linux XP2 RVA 0x28634f0
GreatWorkBuilding::GreatWorkBuilding() {
    m_eBuilding = BuildingTypes::NO_BUILDING;
}

// Linux XP2 RVA 0x2863510
GreatWorkBuilding::GreatWorkBuilding(const GameCore::City::GreatWorkBuilding& rhs) {
    m_eBuilding = rhs.m_eBuilding;
    m_kSlots = rhs.m_kSlots;
}

// Linux XP2 RVA 0x2863560
GameCore::City::GreatWorkBuilding& GreatWorkBuilding::operator=(const GameCore::City::GreatWorkBuilding& rhs) {
    m_eBuilding = rhs.m_eBuilding;
    m_kSlots = rhs.m_kSlots;
    return *this;
}

} // namespace GameCore::City
