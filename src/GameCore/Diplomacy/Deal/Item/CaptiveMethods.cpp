#include "GameCore/Diplomacy/Deal/Item/Captive.hpp"
#include "Data/TypedVariant.hpp"

namespace GameCore::Diplomacy::Deal::Item {

// Linux XP2 RVA 0x3c00520
uint Captive::ms_uiTypeHash = 0x9cadb110;

// Linux XP2 RVA 0x2c6e4c0
uint Captive::GetType() const { return ms_uiTypeHash; }

// Linux XP2 RVA 0x2c6dc80
void Captive::DoTurn(uint dealId) {}

// Linux XP2 RVA 0x2c6e340
Types Captive::GetValueCategory() const { return Types::CAPTIVE; }

// Linux XP2 RVA 0x2c6e4b0
uint Captive::TranslateValueType(uint uiForSubType, uint eValueType) { return eValueType; }

// Linux XP2 RVA 0x2c6dba0
Captive::Captive() { SetCapturedSpyIndex(-1); }

// Linux XP2 RVA 0x2c6e490
int Captive::GetCapturedSpyIndex() const { return static_cast<int>(GetValueType()); }

// Linux XP2 RVA 0x2c6df90
bool Captive::IsEquivalent(const Instance& kItem) const {
    if (Instance::IsEquivalent(kItem)) {
        if (GetCapturedSpyIndex() == static_cast<const Captive&>(kItem).GetCapturedSpyIndex()) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2c6df50
Instance& Captive::operator=(const Instance& rhs) {
    if (this != &rhs && GetType() == rhs.GetType()) {
        Instance::operator=(rhs);
    }
    return *this;
}

} // namespace GameCore::Diplomacy::Deal::Item
