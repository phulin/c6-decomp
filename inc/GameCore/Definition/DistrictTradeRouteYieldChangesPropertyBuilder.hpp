#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class District; }
namespace GameCore::Definition { class District_TradeRouteYield; }

#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/District_TradeRouteYieldReferenceCollection.hpp"

namespace GameCore::Definition {

class DistrictTradeRouteYieldChangesPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DistrictTradeRouteYieldChangesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_TradeRouteYield> > {
public:
    // XP2 declaration 0x228f5b0
    static const char * GetPropertySql();
    // XP2 declaration 0x228f640
    static void AssignProperty(GameCore::Definition::District * district, GameCore::Definition::District_TradeRouteYieldReferenceCollection && tradeRouteYieldChanges);
};

} // namespace GameCore::Definition
