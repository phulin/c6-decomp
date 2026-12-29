#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Cities.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "au/GameCore/Diplomacy/Deal/Item/CitiesMethods.cpp.h"

namespace GameCore::Diplomacy::Deal::Item {

// Linux XP2 RVA 0x3c00524
uint Cities::ms_uiTypeHash = 0xd384eeb7;

// Linux XP2 RVA 0x2c6f5f0
Types Cities::GetValueCategory() const { return Types::CITIES; }

// Linux XP2 RVA 0x2c6ec80
Instance& Cities::operator=(const Instance& rhs) {
    if (this != &rhs && GetType() == rhs.GetType()) {
        Instance::operator=(rhs);
    }
    return *this;
}

} // namespace GameCore::Diplomacy::Deal::Item
