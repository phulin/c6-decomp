#include "GameCore/Diplomacy/Deal/Item/GreatWork.hpp"
#include "Data/TypedVariant.hpp"
#include "au/GameCore/Diplomacy/Deal/Item/GreatWorkMethods.cpp.h"

namespace GameCore::Diplomacy::Deal::Item {

// Linux XP2 RVA 0x3c00530
uint GreatWork::ms_uiTypeHash = 0x7b595c2d;

// Linux XP2 RVA 0x2c71cd0
uint GreatWork::GetType() const { return ms_uiTypeHash; }

// Linux XP2 RVA 0x2c71140
void GreatWork::DoTurn(uint dealId) {}

// Linux XP2 RVA 0x2c71af0
Types GreatWork::GetValueCategory() const { return Types::GREATWORK; }

// Linux XP2 RVA 0x2c71cc0
uint GreatWork::TranslateValueType(uint uiForSubType, uint eValueType) { return eValueType; }

// Linux XP2 RVA 0x2c71060
GreatWork::GreatWork()
    : m_iHeldGreatWork(GreatWorkListIndex::NO_GREAT_WORK_LIST_ITEM) {
    SetGreatWorkIndex(GreatWorkListIndex::NO_GREAT_WORK_LIST_ITEM);
}

// Linux XP2 RVA 0x2c71c60
GreatWorkListIndex GreatWork::GetGreatWorkIndex() const { return static_cast<GreatWorkListIndex>(static_cast<int>(GetValueType())); }

// Linux XP2 RVA 0x2c716b0
Instance& GreatWork::operator=(const Instance& rhs) {
    if (this != &rhs && GetType() == rhs.GetType()) {
        Instance::operator=(rhs);
    }
    return *this;
}

// Linux XP2 RVA 0x2c716f0
bool GreatWork::IsEquivalent(const Instance& kItem) const {
    if (Instance::IsEquivalent(kItem)) {
        if (GetGreatWorkIndex() == static_cast<const GreatWork&>(kItem).GetGreatWorkIndex()) return true;
    }
    return false;
}

} // namespace GameCore::Diplomacy::Deal::Item
