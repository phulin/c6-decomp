#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class BuildingCityAdjacentTerrainReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::BuildingCityAdjacentTerrainReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x22849e0
    static const char * GetPropertySql();
    // XP2 declaration 0x22849f0
    static void AssignProperty(GameCore::Definition::Building * building, const GameCore::Definition::Terrain * cityAdjacentTerrainReference);
};

} // namespace xp2::GameCore::Definition
