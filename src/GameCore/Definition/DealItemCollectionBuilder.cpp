#include "GameCore/Definition/DealItemCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/DealItem.hpp"
#include "au/GameCore/Definition/DealItemCollectionBuilder.cpp.h"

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





} // namespace GameCore::Definition
