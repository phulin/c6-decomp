#include "GameCore/Diplomacy/Deal/Item/Favor.hpp"
#include "au/GameCore/Diplomacy/Deal/Item/FavorMethods.cpp.h"

namespace GameCore::Diplomacy::Deal::Item {

// Linux XP2 RVA 0x3c00528
uint Favor::ms_uiTypeHash = 0x89431d84;

// Linux XP2 RVA 0x2c70470
uint Favor::GetType() const { return ms_uiTypeHash; }

// Linux XP2 RVA 0x2c6fee0
void Favor::DoTurn(uint dealId) {}

// Linux XP2 RVA 0x2c703a0
int Favor::GetAmount() const { return m_iAmount; }

// Linux XP2 RVA 0x2c703b0
void Favor::SetAmount(int iAmount) { m_iAmount = iAmount; }

// Linux XP2 RVA 0x2c702a0
Types Favor::GetValueCategory() const { return Types::FAVOR; }

// Linux XP2 RVA 0x2c75f10
uint Favor::TranslateValueType(uint uiForSubType, uint eValueType) { return eValueType; }



// Linux XP2 RVA 0x2c6fef0
void Favor::Enact(uint dealId) {
    Instance::Enact(dealId);
    DoTransfer();
}

// Linux XP2 RVA 0x2c70080
Instance& Favor::operator=(const Instance& rhs) {
    if (this != &rhs && GetType() == rhs.GetType()) {
        Instance::operator=(rhs);
        m_iAmount = static_cast<const Favor&>(rhs).m_iAmount;
    }
    return *this;
}

// Linux XP2 RVA 0x2c70320
bool Favor::IsEquivalent(const Instance& kItem) const { { if (Instance::IsEquivalent(kItem)) return m_iAmount == static_cast<const Favor&>(kItem).m_iAmount; return false; } }

} // namespace GameCore::Diplomacy::Deal::Item
