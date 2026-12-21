#include "GameCore/Definition/District_TradeRouteYieldCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/District_TradeRouteYield.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f5ab0
GameCore::Definition::District_TradeRouteYield * District_TradeRouteYieldCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2230b90
    auto* row = new District_TradeRouteYield();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetDistrictType(query->GetText(1));
    row->SetYieldChangeAsDomesticDestination(query->GetFloat(2));
    row->SetYieldChangeAsInternationalDestination(query->GetFloat(3));
    row->SetYieldChangeAsOrigin(query->GetFloat(4));
    row->SetYieldType(query->GetText(5));
    return row;
}

// Linux XP2 RVA 0x21f5ba0
const char * District_TradeRouteYieldCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from District_TradeRouteYields";
}

// Linux XP2 RVA 0x21f5bb0
const char * District_TradeRouteYieldCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, DistrictType, YieldChangeAsDomesticDestination, YieldChangeAsInternationalDestination,"
           " YieldChangeAsOrigin, YieldType FROM District_TradeRouteYields ORDER BY rowid";
}

} // namespace GameCore::Definition
