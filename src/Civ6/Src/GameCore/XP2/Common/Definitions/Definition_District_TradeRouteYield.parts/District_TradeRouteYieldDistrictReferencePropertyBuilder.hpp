#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class District; }
namespace GameCore::Definition { class District_TradeRouteYield; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class District_TradeRouteYieldDistrictReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::District_TradeRouteYieldDistrictReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228fc30
    static const char * GetPropertySql();
    // XP2 declaration 0x228fc60
    static void AssignProperty(GameCore::Definition::District_TradeRouteYield * district_TradeRouteYield, const GameCore::Definition::District * districtReference);
};

} // namespace GameCore::Definition
