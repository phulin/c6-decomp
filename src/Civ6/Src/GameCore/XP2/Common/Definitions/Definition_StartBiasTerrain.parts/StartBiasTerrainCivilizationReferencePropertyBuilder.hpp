#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Civilization; }
namespace GameCore::Definition { class StartBiasTerrain; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class StartBiasTerrainCivilizationReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StartBiasTerrainCivilizationReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2321060
    static const char * GetPropertySql();
    // XP2 declaration 0x2321070
    static void AssignProperty(GameCore::Definition::StartBiasTerrain * startBiasTerrain, const GameCore::Definition::Civilization * civilizationReference);
};

} // namespace GameCore::Definition
