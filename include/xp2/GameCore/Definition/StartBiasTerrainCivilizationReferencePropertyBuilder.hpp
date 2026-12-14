#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class StartBiasTerrainCivilizationReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::StartBiasTerrainCivilizationReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2321060
    static const char * GetPropertySql();
    // XP2 declaration 0x2321070
    static void AssignProperty(GameCore::Definition::StartBiasTerrain * startBiasTerrain, const GameCore::Definition::Civilization * civilizationReference);
};

} // namespace xp2::GameCore::Definition
