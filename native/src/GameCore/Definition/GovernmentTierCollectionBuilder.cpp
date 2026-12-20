#include "GameCore/Definition/GovernmentTierCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/GovernmentTier.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fb0b0
GameCore::Definition::GovernmentTier * GovernmentTierCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    auto row = std::make_unique<GovernmentTier>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetSorting(query->GetInt(1));
    row->SetTierType(query->GetText(2));
    return row.release();
}

// Linux XP2 RVA 0x21fb150
const char * GovernmentTierCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from GovernmentTiers";
}

// Linux XP2 RVA 0x21fb160
const char * GovernmentTierCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Sorting, TierType FROM GovernmentTiers ORDER BY rowid";
}

} // namespace GameCore::Definition
