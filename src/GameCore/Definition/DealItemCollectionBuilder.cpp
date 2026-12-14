#include "GameCore/Definition/DealItemCollectionBuilder.hpp"
#include "Database/interfaces.hpp"
#include "GameCore/Definition/deal_item.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f1bd0
DealItem* DealItemCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1* query) {
    auto row = std::make_unique<DealItem>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetIsAllowDurationTrade(query->GetBool(1));
    row->SetDealItemType(query->GetText(2));
    row->SetDescription(query->GetText(3));
    row->SetName(query->GetText(4));
    return row.release();
}

// Linux XP2 RVA 0x21f1cb0
const char* DealItemCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from DealItems";
}

// Linux XP2 RVA 0x21f1cc0
const char* DealItemCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AllowDurationTrade, DealItemType, Description, Name FROM DealItems ORDER BY rowid";
}

} // namespace GameCore::Definition
