#include <utility>
#include "GameCore/Definition/DistrictTradeRouteYieldChangesPropertyBuilder.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/District_TradeRouteYield.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x228f5b0
const char * DistrictTradeRouteYieldChangesPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from District_TradeRouteYields as T1 "
           "inner join Districts as T2 on T2.DistrictType = T1.DistrictType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x228f640
void DistrictTradeRouteYieldChangesPropertyBuilder::AssignProperty(District * district, District_TradeRouteYieldReferenceCollection && tradeRouteYieldChanges) {
    district->SetTradeRouteYieldChanges(std::move(tradeRouteYieldChanges));
}

} // namespace GameCore::Definition
