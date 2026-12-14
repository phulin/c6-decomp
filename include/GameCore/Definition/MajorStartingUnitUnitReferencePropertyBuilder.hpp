#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class MajorStartingUnitUnitReferencePropertyBuilder : public ScalerPropertyBuilder<MajorStartingUnitUnitReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::MajorStartingUnit * majorStartingUnit, const GameCore::Definition::Unit * unitReference);
};

} // namespace GameCore::Definition
