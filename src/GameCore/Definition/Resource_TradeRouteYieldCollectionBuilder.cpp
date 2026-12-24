#include "GameCore/Definition/Resource_TradeRouteYieldCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Resource_TradeRouteYield.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2216540
GameCore::Definition::Resource_TradeRouteYield * Resource_TradeRouteYieldCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x226cda0
    auto* row = new Resource_TradeRouteYield();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetResourceType(query->GetText(1));
    row->SetYieldChange(query->GetInt(2));
    row->SetYieldType(query->GetText(3));
    return row;
}

// Linux XP2 RVA 0x2216600
const char * Resource_TradeRouteYieldCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Resource_TradeRouteYields";
}

// Linux XP2 RVA 0x2216610
const char * Resource_TradeRouteYieldCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ResourceType, YieldChange, YieldType FROM Resource_TradeRouteYields ORDER BY rowid";
}

} // namespace GameCore::Definition
