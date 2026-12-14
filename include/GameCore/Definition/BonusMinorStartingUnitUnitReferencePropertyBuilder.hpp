#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class BonusMinorStartingUnitUnitReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::BonusMinorStartingUnitUnitReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2284200
    static const char * GetPropertySql();
    // XP2 declaration 0x2284210
    static void AssignProperty(GameCore::Definition::BonusMinorStartingUnit * bonusMinorStartingUnit, const GameCore::Definition::Unit * unitReference);
};

} // namespace GameCore::Definition
