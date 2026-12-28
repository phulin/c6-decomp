#include "GameCore/Diplomacy/Deal/Item/Gold.hpp"
#include "au/GameCore/Diplomacy/Deal/Item/GoldMethods.cpp.h"

namespace GameCore::Diplomacy::Deal::Item {

// Linux XP2 RVA 0x3c0052c
uint Gold::ms_uiTypeHash = 0x05eb0df7;

// Linux XP2 RVA 0x2c70ee0
uint Gold::GetType() const { return ms_uiTypeHash; }

// Linux XP2 RVA 0x2c70d30
int Gold::GetAmount() const { return m_iAmount; }

// Linux XP2 RVA 0x2c70d40
void Gold::SetAmount(int iAmount) { m_iAmount = iAmount; }

// Linux XP2 RVA 0x2c70be0
Types Gold::GetValueCategory() const { return Types::GOLD; }

// Linux XP2 RVA 0x2c75f30
uint Gold::TranslateValueType(uint uiForSubType, uint eValueType) { return eValueType; }



// Linux XP2 RVA 0x2c708b0
Instance& Gold::operator=(const Instance& rhs) {
    if (this != &rhs && GetType() == rhs.GetType()) {
        Instance::operator=(rhs);
        m_iAmount = static_cast<const Gold&>(rhs).m_iAmount;
    }
    return *this;
}

// Linux XP2 RVA 0x2c70c70
bool Gold::IsEquivalent(const Instance& kItem) const { { if (Instance::IsEquivalent(kItem)) return m_iAmount == static_cast<const Gold&>(kItem).m_iAmount; return false; } }

} // namespace GameCore::Diplomacy::Deal::Item
