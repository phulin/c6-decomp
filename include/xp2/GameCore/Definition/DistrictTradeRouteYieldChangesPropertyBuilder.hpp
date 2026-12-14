#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class DistrictTradeRouteYieldChangesPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::DistrictTradeRouteYieldChangesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_TradeRouteYield>">> {
public:
    // XP2 declaration 0x228f5b0
    static const char * GetPropertySql();
    // XP2 declaration 0x228f640
    static void AssignProperty(GameCore::Definition::District * district, GameCore::Definition::District_TradeRouteYieldReferenceCollection && tradeRouteYieldChanges);
};

} // namespace xp2::GameCore::Definition
