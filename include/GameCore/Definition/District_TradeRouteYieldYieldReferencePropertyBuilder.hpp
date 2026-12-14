#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class District_TradeRouteYieldYieldReferencePropertyBuilder : public ScalerPropertyBuilder<District_TradeRouteYieldYieldReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::District_TradeRouteYield * district_TradeRouteYield, const GameCore::Definition::Yield * yieldReference);
};

} // namespace GameCore::Definition
