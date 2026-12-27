#include "GameCore/Definition/Resource_TradeRouteYieldYieldReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Resource_TradeRouteYield.hpp"
#include "GameCore/Definition/Yield.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2320580
const char * Resource_TradeRouteYieldYieldReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Yields as T1 "
           "inner join Resource_TradeRouteYields as T2 on T2.YieldType = T1.YieldType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2320590
void Resource_TradeRouteYieldYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::Resource_TradeRouteYield * row, const GameCore::Definition::Yield * value) {
    row->SetYieldReference(value);
}

} // namespace GameCore::Definition
