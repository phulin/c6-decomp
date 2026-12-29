#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Building; }
namespace GameCore::Definition { class Terrain; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class BuildingCityAdjacentTerrainReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BuildingCityAdjacentTerrainReferencePropertyBuilder> {
public:
    // XP2 declaration 0x22849e0
    static const char * GetPropertySql();
    // XP2 declaration 0x22849f0
    static void AssignProperty(GameCore::Definition::Building * building, const GameCore::Definition::Terrain * cityAdjacentTerrainReference);
};

} // namespace GameCore::Definition
