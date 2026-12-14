#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class UnitYieldReferencePropertyBuilder : public ScalerPropertyBuilder<UnitYieldReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Unit * unit, const GameCore::Definition::Yield * yieldReference);
};

} // namespace GameCore::Definition
