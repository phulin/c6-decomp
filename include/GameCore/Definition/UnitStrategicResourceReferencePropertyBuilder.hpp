#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class UnitStrategicResourceReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::UnitStrategicResourceReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x23248d0
    static const char * GetPropertySql();
    // XP2 declaration 0x23248e0
    static void AssignProperty(GameCore::Definition::Unit * unit, const GameCore::Definition::Resource * strategicResourceReference);
};

} // namespace GameCore::Definition
