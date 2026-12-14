#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class ResourceTradeRouteYieldChangesPropertyBuilder : public CollectionPropertyBuilder<ResourceTradeRouteYieldChangesPropertyBuilder, Resource_TradeRouteYieldReferenceCollection> {
public:
    // XP2 declaration 0x231fd40
    static const char * GetPropertySql();
    // XP2 declaration 0x231fdd0
    static void AssignProperty(GameCore::Definition::Resource * resource, GameCore::Definition::Resource_TradeRouteYieldReferenceCollection && tradeRouteYieldChanges);
};

} // namespace GameCore::Definition
