#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Resource; }
namespace GameCore::Definition { class Resource_TradeRouteYield; }

#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/Resource_TradeRouteYieldReferenceCollection.hpp"

namespace GameCore::Definition {

class ResourceTradeRouteYieldChangesPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ResourceTradeRouteYieldChangesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_TradeRouteYield> > {
public:
    // XP2 declaration 0x231fd40
    static const char * GetPropertySql();
    // XP2 declaration 0x231fdd0
    static void AssignProperty(GameCore::Definition::Resource * resource, GameCore::Definition::Resource_TradeRouteYieldReferenceCollection && tradeRouteYieldChanges);
};

} // namespace GameCore::Definition
