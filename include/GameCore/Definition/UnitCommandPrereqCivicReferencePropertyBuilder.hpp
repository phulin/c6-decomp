#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class UnitCommandPrereqCivicReferencePropertyBuilder : public ScalerPropertyBuilder<UnitCommandPrereqCivicReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::UnitCommand * unitCommand, const GameCore::Definition::Civic * prereqCivicReference);
};

} // namespace GameCore::Definition
