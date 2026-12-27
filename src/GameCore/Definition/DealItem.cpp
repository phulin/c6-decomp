#include "String/BasicT.inl"
#include "GameCore/Definition/DealItem.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/DealItem.cpp.h"











namespace GameCore::Definition {

// Linux XP2 RVA 0x21f1b50
void DealItem::SetDealItemType(const char * dealItemType) {
    if (dealItemType) {
        m_DealItemType = dealItemType;
        m_DealItemTypeHash = GameCore::Utilities::MakeHash(dealItemType);
    } else {
        m_DealItemType.Empty();
        m_DealItemTypeHash = 0;
    }
}













} // namespace GameCore::Definition
