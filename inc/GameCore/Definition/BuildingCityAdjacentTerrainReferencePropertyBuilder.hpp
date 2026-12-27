#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Building; }
namespace GameCore::Definition { class Terrain; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class BuildingCityAdjacentTerrainReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BuildingCityAdjacentTerrainReferencePropertyBuilder> {
public:
    // XP2 declaration 0x22849e0
    static const char * GetPropertySql();
    // XP2 declaration 0x22849f0
    static void AssignProperty(GameCore::Definition::Building * building, const GameCore::Definition::Terrain * cityAdjacentTerrainReference);
};

} // namespace GameCore::Definition
