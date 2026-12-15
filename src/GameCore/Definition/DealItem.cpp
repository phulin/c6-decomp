#include "GameCore/Definition/DealItem.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f1b50
void DealItem::SetDealItemType(const char* dealItemType) {
    m_DealItemType = dealItemType ? dealItemType : "";
    m_DealItemTypeHash = dealItemType ? GameCore::Utilities::MakeHash(dealItemType) : 0;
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


namespace GameCore::Definition {

    // Linux XP2 RVA 0x222b5a0
    void DealItem::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22bb2c0
    void DealItem::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x222b5b0
    void DealItem::SetIsAllowDurationTrade(bool allowDurationTrade) { m_AllowDurationTrade = allowDurationTrade; }

    // Linux XP2 RVA 0x2c70eb0
    [[nodiscard]] bool DealItem::IsAllowDurationTrade() const { return m_AllowDurationTrade; }

    // Linux XP2 RVA 0x22bb7f0
    [[nodiscard]] std::uint32_t DealItem::GetTypeHash() const { return m_DealItemTypeHash; }

}
