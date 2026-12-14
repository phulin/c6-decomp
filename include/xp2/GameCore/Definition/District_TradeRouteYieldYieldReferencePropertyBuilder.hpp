#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class District_TradeRouteYieldYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::District_TradeRouteYieldYieldReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x228fc80
    static const char * GetPropertySql();
    // XP2 declaration 0x228fc90
    static void AssignProperty(GameCore::Definition::District_TradeRouteYield * district_TradeRouteYield, const GameCore::Definition::Yield * yieldReference);
};

} // namespace xp2::GameCore::Definition
