#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class UnitObsoleteTechReferencePropertyBuilder : public ScalerPropertyBuilder<UnitObsoleteTechReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Unit * unit, const GameCore::Definition::Technology * obsoleteTechReference);
};

} // namespace GameCore::Definition
