#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/ResourceTradeRouteYieldChangesPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
namespace GameCore::Definition {
inline const char * ResourceTradeRouteYieldChangesPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Resource_TradeRouteYields as T1 "
           "inner join Resources as T2 on T2.ResourceType = T1.ResourceType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void ResourceTradeRouteYieldChangesPropertyBuilder::AssignProperty(Resource * resource, Resource_TradeRouteYieldReferenceCollection && tradeRouteYieldChanges) {
    resource->SetTradeRouteYieldChanges(std::move(tradeRouteYieldChanges));
}
}
