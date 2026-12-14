#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class Improvement_ValidTerrainPrereqTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::Improvement_ValidTerrainPrereqTechReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2298f60
    static const char * GetPropertySql();
    // XP2 declaration 0x2298f70
    static void AssignProperty(GameCore::Definition::Improvement_ValidTerrain * improvement_ValidTerrain, const GameCore::Definition::Technology * prereqTechReference);
};

} // namespace xp2::GameCore::Definition
