#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class District_TradeRouteYield; }
namespace GameCore::Definition { class Yield; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class District_TradeRouteYieldYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::District_TradeRouteYieldYieldReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228fc80
    static const char * GetPropertySql();
    // XP2 declaration 0x228fc90
    static void AssignProperty(GameCore::Definition::District_TradeRouteYield * district_TradeRouteYield, const GameCore::Definition::Yield * yieldReference);
};

} // namespace GameCore::Definition
