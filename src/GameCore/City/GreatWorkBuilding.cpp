#include "GameCore/City/GreatWorkBuilding.hpp"
#include "GameCore/City/GreatWorkSlot.hpp"
#include "Types/Vector.inl"
#include "au/GameCore/City/GreatWorkBuilding.cpp.h"

namespace GameCore::City {



// Linux XP2 RVA 0x2863510
GreatWorkBuilding::GreatWorkBuilding(const GameCore::City::GreatWorkBuilding& rhs) {
    m_eBuilding = rhs.m_eBuilding;
    m_kSlots = rhs.m_kSlots;
}



} // namespace GameCore::City
