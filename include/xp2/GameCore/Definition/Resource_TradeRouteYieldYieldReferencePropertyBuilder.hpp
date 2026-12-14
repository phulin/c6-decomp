#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class Resource_TradeRouteYieldYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::Resource_TradeRouteYieldYieldReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2320580
    static const char * GetPropertySql();
    // XP2 declaration 0x2320590
    static void AssignProperty(GameCore::Definition::Resource_TradeRouteYield * resource_TradeRouteYield, const GameCore::Definition::Yield * yieldReference);
};

} // namespace xp2::GameCore::Definition
