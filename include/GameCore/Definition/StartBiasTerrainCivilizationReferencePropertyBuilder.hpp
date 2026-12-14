#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class StartBiasTerrainCivilizationReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::StartBiasTerrainCivilizationReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2321060
    static const char * GetPropertySql();
    // XP2 declaration 0x2321070
    static void AssignProperty(GameCore::Definition::StartBiasTerrain * startBiasTerrain, const GameCore::Definition::Civilization * civilizationReference);
};

} // namespace GameCore::Definition
