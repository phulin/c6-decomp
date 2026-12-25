#include "GameCore/Diplomacy/Deal/Item/Cities.hpp"
#include "Data/TypedVariant.hpp"

namespace GameCore::Diplomacy::Deal::Item {

// Linux XP2 RVA 0x3c00524
uint Cities::ms_uiTypeHash = 0xd384eeb7;

// Linux XP2 RVA 0x2c6fe70
uint Cities::GetType() const { return ms_uiTypeHash; }

// Linux XP2 RVA 0x2c6e5f0
void Cities::DoTurn(uint dealId) {}

// Linux XP2 RVA 0x2c6f5f0
Types Cities::GetValueCategory() const { return Types::CITIES; }

// Linux XP2 RVA 0x2c6fe50
uint Cities::TranslateValueType(uint uiForSubType, uint eValueType) { return eValueType; }

// Linux XP2 RVA 0x2c6e510
Cities::Cities() { SetCityID(~0u); }

// Linux XP2 RVA 0x2c6fe40
uint Cities::GetCityID() const { return static_cast<uint>(GetValueType()); }

// Linux XP2 RVA 0x2c6ec80
Instance& Cities::operator=(const Instance& rhs) {
    if (this != &rhs && GetType() == rhs.GetType()) {
        Instance::operator=(rhs);
    }
    return *this;
}

} // namespace GameCore::Diplomacy::Deal::Item
