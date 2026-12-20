#include <utility>
#include "GameCore/Definition/ResourceTradeRouteYieldChangesPropertyBuilder.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Resource_TradeRouteYield.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231fd40
const char * ResourceTradeRouteYieldChangesPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Resource_TradeRouteYields as T1 "
           "inner join Resources as T2 on T2.ResourceType = T1.ResourceType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x231fdd0
void ResourceTradeRouteYieldChangesPropertyBuilder::AssignProperty(Resource * resource, Resource_TradeRouteYieldReferenceCollection && tradeRouteYieldChanges) {
    resource->SetTradeRouteYieldChanges(std::move(tradeRouteYieldChanges));
}

} // namespace GameCore::Definition
