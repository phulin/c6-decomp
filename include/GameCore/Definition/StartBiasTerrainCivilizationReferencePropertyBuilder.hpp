#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class StartBiasTerrainCivilizationReferencePropertyBuilder : public ScalerPropertyBuilder<StartBiasTerrainCivilizationReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::StartBiasTerrain * startBiasTerrain, const GameCore::Definition::Civilization * civilizationReference);
};

} // namespace GameCore::Definition
