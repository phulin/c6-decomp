#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class BonusMinorStartingUnitEraReferencePropertyBuilder : public ScalerPropertyBuilder<BonusMinorStartingUnitEraReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::BonusMinorStartingUnit * bonusMinorStartingUnit, const GameCore::Definition::Era * eraReference);
};

} // namespace GameCore::Definition
