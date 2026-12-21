#include "String/BasicT.inl"
#include "GameCore/Definition/DealItem.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x222b5a0
void GameCore::Definition::DealItem::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x222b5b0
void GameCore::Definition::DealItem::SetIsAllowDurationTrade(bool allowDurationTrade) {
    this->m_AllowDurationTrade = allowDurationTrade;
}

// Linux XP2 RVA 0x22bb2c0
void GameCore::Definition::DealItem::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x22bb7f0
uint32 GameCore::Definition::DealItem::GetTypeHash() const {
    return m_DealItemTypeHash;
}

// Linux XP2 RVA 0x2c70eb0
bool GameCore::Definition::DealItem::IsAllowDurationTrade() const {
    return m_AllowDurationTrade;
}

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

// Linux XP2 RVA 0x21f1b90
void DealItem::SetDescription(const char * description) {
    if (description) {
        m_Description = description;
    } else {
        m_Description.Empty();
    }
}

// Linux XP2 RVA 0x21f1bb0
void DealItem::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}

// Linux XP2 RVA 0x231b600
void DealItem::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231b630
const char * DealItem::GetTypeName() const {
    return m_DealItemType.c_str();
}

// Linux XP2 RVA 0x2c85330
const char * DealItem::GetName() const {
    return m_Name.c_str();
}

// Linux XP2 RVA 0x222b520
DealItem::DealItem() = default;

// Linux XP2 RVA 0x227a470
// Linux XP2 RVA 0x227a4b0
DealItem::~DealItem() = default;

} // namespace GameCore::Definition
