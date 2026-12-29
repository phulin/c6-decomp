#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_TradeRouteYield.h"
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
