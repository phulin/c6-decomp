#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class ResourceTradeRouteYieldChangesPropertyBuilder : public CollectionPropertyBuilder<ResourceTradeRouteYieldChangesPropertyBuilder, Resource_TradeRouteYieldReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Resource * resource, GameCore::Definition::Resource_TradeRouteYieldReferenceCollection && tradeRouteYieldChanges);
};

} // namespace GameCore::Definition
