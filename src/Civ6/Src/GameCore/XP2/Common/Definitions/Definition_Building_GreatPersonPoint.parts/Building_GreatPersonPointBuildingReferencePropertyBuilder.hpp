#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Building; }
namespace GameCore::Definition { class Building_GreatPersonPoint; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class Building_GreatPersonPointBuildingReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Building_GreatPersonPointBuildingReferencePropertyBuilder> {
public:
    // XP2 declaration 0x22875d0
    static const char * GetPropertySql();
    // XP2 declaration 0x2287600
    static void AssignProperty(GameCore::Definition::Building_GreatPersonPoint * building_GreatPersonPoint, const GameCore::Definition::Building * buildingReference);
};

} // namespace GameCore::Definition
