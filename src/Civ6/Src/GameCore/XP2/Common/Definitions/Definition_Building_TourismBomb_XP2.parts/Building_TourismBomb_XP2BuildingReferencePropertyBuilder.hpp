#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Building; }
namespace GameCore::Definition { class Building_TourismBomb_XP2; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class Building_TourismBomb_XP2BuildingReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Building_TourismBomb_XP2BuildingReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2287ae0
    static const char * GetPropertySql();
    // XP2 declaration 0x2287b20
    static void AssignProperty(GameCore::Definition::Building_TourismBomb_XP2 * building_TourismBomb_XP2, const GameCore::Definition::Building * buildingReference);
};

} // namespace GameCore::Definition
