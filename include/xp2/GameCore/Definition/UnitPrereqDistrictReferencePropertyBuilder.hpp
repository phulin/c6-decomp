#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class UnitPrereqDistrictReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::UnitPrereqDistrictReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2324460
    static const char * GetPropertySql();
    // XP2 declaration 0x2324470
    static void AssignProperty(GameCore::Definition::Unit * unit, const GameCore::Definition::District * prereqDistrictReference);
};

} // namespace xp2::GameCore::Definition
