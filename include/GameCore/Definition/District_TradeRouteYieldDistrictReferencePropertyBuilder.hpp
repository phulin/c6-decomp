#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class District_TradeRouteYieldDistrictReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::District_TradeRouteYieldDistrictReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x228fc30
    static const char * GetPropertySql();
    // XP2 declaration 0x228fc60
    static void AssignProperty(GameCore::Definition::District_TradeRouteYield * district_TradeRouteYield, const GameCore::Definition::District * districtReference);
};

} // namespace GameCore::Definition
