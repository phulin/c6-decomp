#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class District; }
namespace GameCore::Definition { class District_TradeRouteYield; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

class DistrictTradeRouteYieldChangesPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DistrictTradeRouteYieldChangesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_TradeRouteYield> > {
public:
    // XP2 declaration 0x228f5b0
    static const char * GetPropertySql();
    // XP2 declaration 0x228f640
    static void AssignProperty(GameCore::Definition::District * district, GameCore::Definition::District_TradeRouteYieldReferenceCollection && tradeRouteYieldChanges);
};

} // namespace GameCore::Definition
