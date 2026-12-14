#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class BuildingAdjacentDistrictReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::BuildingAdjacentDistrictReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x22845b0
    static const char * GetPropertySql();
    // XP2 declaration 0x22845e0
    static void AssignProperty(GameCore::Definition::Building * building, const GameCore::Definition::District * adjacentDistrictReference);
};

} // namespace GameCore::Definition
