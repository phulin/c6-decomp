#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class UnitStrategicResourceReferencePropertyBuilder : public ScalerPropertyBuilder<UnitStrategicResourceReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Unit * unit, const GameCore::Definition::Resource * strategicResourceReference);
};

} // namespace GameCore::Definition
