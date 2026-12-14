#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class Improvement_ValidAdjacentTerrainImprovementReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::Improvement_ValidAdjacentTerrainImprovementReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2298cc0
    static const char * GetPropertySql();
    // XP2 declaration 0x2298cf0
    static void AssignProperty(GameCore::Definition::Improvement_ValidAdjacentTerrain * improvement_ValidAdjacentTerrain, const GameCore::Definition::Improvement * improvementReference);
};

} // namespace xp2::GameCore::Definition
