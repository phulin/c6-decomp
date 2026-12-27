#pragma once
#include "GameCore/Definition/Resource_TradeRouteYieldCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * Resource_TradeRouteYieldCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Resource_TradeRouteYields";
}
}
namespace GameCore::Definition {
inline const char * Resource_TradeRouteYieldCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ResourceType, YieldChange, YieldType FROM Resource_TradeRouteYields ORDER BY rowid";
}
}
