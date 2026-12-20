#include "GameCore/Definition/District_TradeRouteYieldYieldReferencePropertyBuilder.hpp"
#include "GameCore/Definition/District_TradeRouteYield.hpp"
#include "GameCore/Definition/Yield.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x228fc80
const char * District_TradeRouteYieldYieldReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Yields as T1 "
           "inner join District_TradeRouteYields as T2 on T2.YieldType = T1.YieldType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x228fc90
void District_TradeRouteYieldYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::District_TradeRouteYield * row, const GameCore::Definition::Yield * value) {
    row->SetYieldReference(value);
}

} // namespace GameCore::Definition
