#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Improvement_ValidBuildUnitUnitReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::Improvement_ValidBuildUnitUnitReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2298d40
    static const char * GetPropertySql();
    // XP2 declaration 0x2298d70
    static void AssignProperty(GameCore::Definition::Improvement_ValidBuildUnit * improvement_ValidBuildUnit, const GameCore::Definition::Unit * unitReference);
};

} // namespace GameCore::Definition
