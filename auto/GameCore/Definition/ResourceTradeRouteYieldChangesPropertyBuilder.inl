#pragma once
#include "GameCore/Definition/ResourceTradeRouteYieldChangesPropertyBuilder.hpp"
#include "GameCore/Definition/Resource.hpp"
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
