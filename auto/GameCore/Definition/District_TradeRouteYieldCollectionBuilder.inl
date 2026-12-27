#pragma once
#include "GameCore/Definition/District_TradeRouteYieldCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * District_TradeRouteYieldCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from District_TradeRouteYields";
}
}
namespace GameCore::Definition {
inline const char * District_TradeRouteYieldCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, DistrictType, YieldChangeAsDomesticDestination, YieldChangeAsInternationalDestination,"
           " YieldChangeAsOrigin, YieldType FROM District_TradeRouteYields ORDER BY rowid";
}
}
