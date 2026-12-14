#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class Improvement_ValidTerrainImprovementReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::Improvement_ValidTerrainImprovementReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2298ed0
    static const char * GetPropertySql();
    // XP2 declaration 0x2298f10
    static void AssignProperty(GameCore::Definition::Improvement_ValidTerrain * improvement_ValidTerrain, const GameCore::Definition::Improvement * improvementReference);
};

} // namespace xp2::GameCore::Definition
