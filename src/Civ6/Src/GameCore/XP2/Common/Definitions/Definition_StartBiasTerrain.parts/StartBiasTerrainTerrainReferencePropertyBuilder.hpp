#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class StartBiasTerrain; }
namespace GameCore::Definition { class Terrain; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class StartBiasTerrainTerrainReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StartBiasTerrainTerrainReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2321090
    static const char * GetPropertySql();
    // XP2 declaration 0x23210a0
    static void AssignProperty(GameCore::Definition::StartBiasTerrain * startBiasTerrain, const GameCore::Definition::Terrain * terrainReference);
};

} // namespace GameCore::Definition
