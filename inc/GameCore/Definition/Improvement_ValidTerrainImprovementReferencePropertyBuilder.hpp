#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Improvement; }
namespace GameCore::Definition { class Improvement_ValidTerrain; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Improvement_ValidTerrainImprovementReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_ValidTerrainImprovementReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2298ed0
    static const char * GetPropertySql();
    // XP2 declaration 0x2298f10
    static void AssignProperty(GameCore::Definition::Improvement_ValidTerrain * improvement_ValidTerrain, const GameCore::Definition::Improvement * improvementReference);
};

} // namespace GameCore::Definition
