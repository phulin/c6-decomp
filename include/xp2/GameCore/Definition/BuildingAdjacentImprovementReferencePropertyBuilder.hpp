#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class BuildingAdjacentImprovementReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::BuildingAdjacentImprovementReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2284600
    static const char * GetPropertySql();
    // XP2 declaration 0x2284610
    static void AssignProperty(GameCore::Definition::Building * building, const GameCore::Definition::Improvement * adjacentImprovementReference);
};

} // namespace xp2::GameCore::Definition
