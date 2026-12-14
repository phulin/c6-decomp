#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Resource_TradeRouteYieldYieldReferencePropertyBuilder : public ScalerPropertyBuilder<Resource_TradeRouteYieldYieldReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Resource_TradeRouteYield * resource_TradeRouteYield, const GameCore::Definition::Yield * yieldReference);
};

} // namespace GameCore::Definition
