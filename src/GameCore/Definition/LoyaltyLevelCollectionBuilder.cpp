#include "GameCore/Definition/LoyaltyLevelCollectionBuilder.hpp"
#include "Database/interfaces.hpp"
#include "GameCore/Definition/loyalty_level.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2201a10
LoyaltyLevel* LoyaltyLevelCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1* query) {
    auto row = std::make_unique<LoyaltyLevel>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetDescription(query->ColumnType(1) == Database::Null ? nullptr : query->GetText(1));
    row->SetGrowthChange(query->GetFloat(2));
    row->SetIdentityChange(query->GetFloat(3));
    row->SetLoyaltyLevelType(query->GetText(4));
    row->SetLoyaltyMax(query->GetInt(5));
    row->SetLoyaltyMin(query->GetInt(6));
    row->SetName(query->GetText(7));
    row->SetYieldChange(query->GetFloat(8));
    return row.release();
}

// Linux XP2 RVA 0x2201b70
const char* LoyaltyLevelCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from LoyaltyLevels";
}

// Linux XP2 RVA 0x2201b80
const char* LoyaltyLevelCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Description, GrowthChange, IdentityChange, LoyaltyLevelType, LoyaltyMax, LoyaltyMin, "
           "Name, YieldChange FROM LoyaltyLevels ORDER BY rowid";
}

} // namespace GameCore::Definition
