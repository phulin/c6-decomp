#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class BonusMinorStartingUnitUnitReferencePropertyBuilder : public ScalerPropertyBuilder<BonusMinorStartingUnitUnitReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::BonusMinorStartingUnit * bonusMinorStartingUnit, const GameCore::Definition::Unit * unitReference);
};

} // namespace GameCore::Definition
