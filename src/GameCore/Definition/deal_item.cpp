#include "GameCore/Definition/deal_item.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f1b50
void DealItem::SetDealItemType(const char* dealItemType) {
    m_DealItemType = dealItemType ? dealItemType : "";
    m_DealItemTypeHash = dealItemType ? c6::initialization::MakeHash(dealItemType) : 0;
}

// Linux XP2 RVA 0x21f1b90
void DealItem::SetDescription(const char* description) {
    m_Description = description ? description : "";
}

// Linux XP2 RVA 0x21f1bb0
void DealItem::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x222b520
DealItem::DealItem() = default;

// Linux XP2 RVA 0x227a470
// Linux XP2 RVA 0x227a4b0
DealItem::~DealItem() = default;

// Linux XP2 RVA 0x231b600
void DealItem::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231b630
const char* DealItem::GetTypeName() const {
    return m_DealItemType.c_str();
}

// Linux XP2 RVA 0x2c85330
const char* DealItem::GetName() const {
    return m_Name.c_str();
}

} // namespace GameCore::Definition
