#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DealItem.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f1bd0
GameCore::Definition::DealItem * DealItemCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x222b520
    auto* row = new DealItem();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetIsAllowDurationTrade(query->GetBool(1));
    row->SetDealItemType(query->GetText(2));
    row->SetDescription(query->GetText(3));
    row->SetName(query->GetText(4));
    return row;
}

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

// Linux XP2 RVA 0x21f1cb0
const char * DealItemCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from DealItems";
}

// Linux XP2 RVA 0x21f1cc0
const char * DealItemCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AllowDurationTrade, DealItemType, Description, Name FROM DealItems ORDER BY rowid";
}

} // namespace GameCore::Definition
