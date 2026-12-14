#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class StartBiasTerrainTerrainReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::StartBiasTerrainTerrainReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2321090
    static const char * GetPropertySql();
    // XP2 declaration 0x23210a0
    static void AssignProperty(GameCore::Definition::StartBiasTerrain * startBiasTerrain, const GameCore::Definition::Terrain * terrainReference);
};

} // namespace xp2::GameCore::Definition
