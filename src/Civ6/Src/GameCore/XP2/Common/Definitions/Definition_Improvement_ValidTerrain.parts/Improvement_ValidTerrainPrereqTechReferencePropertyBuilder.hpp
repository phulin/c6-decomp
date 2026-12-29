#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Improvement_ValidTerrain; }
namespace GameCore::Definition { class Technology; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class Improvement_ValidTerrainPrereqTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_ValidTerrainPrereqTechReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2298f60
    static const char * GetPropertySql();
    // XP2 declaration 0x2298f70
    static void AssignProperty(GameCore::Definition::Improvement_ValidTerrain * improvement_ValidTerrain, const GameCore::Definition::Technology * prereqTechReference);
};

} // namespace GameCore::Definition
