#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class DistrictTradeRouteYieldChangesPropertyBuilder : public CollectionPropertyBuilder<DistrictTradeRouteYieldChangesPropertyBuilder, District_TradeRouteYieldReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::District * district, GameCore::Definition::District_TradeRouteYieldReferenceCollection && tradeRouteYieldChanges);
};

} // namespace GameCore::Definition
