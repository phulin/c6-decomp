#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class UnitPrereqDistrictReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::UnitPrereqDistrictReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2324460
    static const char * GetPropertySql();
    // XP2 declaration 0x2324470
    static void AssignProperty(GameCore::Definition::Unit * unit, const GameCore::Definition::District * prereqDistrictReference);
};

} // namespace GameCore::Definition
