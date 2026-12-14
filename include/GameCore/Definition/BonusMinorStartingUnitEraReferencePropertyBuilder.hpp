#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class BonusMinorStartingUnitEraReferencePropertyBuilder : public ScalerPropertyBuilder<BonusMinorStartingUnitEraReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2284170
    static const char * GetPropertySql();
    // XP2 declaration 0x22841d0
    static void AssignProperty(GameCore::Definition::BonusMinorStartingUnit * bonusMinorStartingUnit, const GameCore::Definition::Era * eraReference);
};

} // namespace GameCore::Definition
