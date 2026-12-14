#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class BuildingPrereqDistrictReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::BuildingPrereqDistrictReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2285810
    static const char * GetPropertySql();
    // XP2 declaration 0x2285820
    static void AssignProperty(GameCore::Definition::Building * building, const GameCore::Definition::District * prereqDistrictReference);
};

} // namespace xp2::GameCore::Definition
