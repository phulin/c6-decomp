#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictTradeRouteYieldChangesPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
namespace GameCore::Definition {
inline const char * DistrictTradeRouteYieldChangesPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from District_TradeRouteYields as T1 "
           "inner join Districts as T2 on T2.DistrictType = T1.DistrictType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void DistrictTradeRouteYieldChangesPropertyBuilder::AssignProperty(District * district, District_TradeRouteYieldReferenceCollection && tradeRouteYieldChanges) {
    district->SetTradeRouteYieldChanges(std::move(tradeRouteYieldChanges));
}
}
