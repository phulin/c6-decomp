#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Improvement_ValidBuildUnitUnitReferencePropertyBuilder : public ScalerPropertyBuilder<Improvement_ValidBuildUnitUnitReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Improvement_ValidBuildUnit * improvement_ValidBuildUnit, const GameCore::Definition::Unit * unitReference);
};

} // namespace GameCore::Definition
