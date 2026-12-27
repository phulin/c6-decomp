#include "GameCore/Definition/District_TradeRouteYieldDistrictReferencePropertyBuilder.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/District_TradeRouteYield.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x228fc30
const char * District_TradeRouteYieldDistrictReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Districts as T1 "
           "inner join District_TradeRouteYields as T2 on T2.DistrictType = T1.DistrictType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x228fc60
void District_TradeRouteYieldDistrictReferencePropertyBuilder::AssignProperty(GameCore::Definition::District_TradeRouteYield * row, const GameCore::Definition::District * value) {
    row->SetDistrictReference(value);
}

} // namespace GameCore::Definition
