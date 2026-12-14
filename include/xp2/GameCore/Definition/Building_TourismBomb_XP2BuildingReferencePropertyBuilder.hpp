#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class Building_TourismBomb_XP2BuildingReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::Building_TourismBomb_XP2BuildingReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2287ae0
    static const char * GetPropertySql();
    // XP2 declaration 0x2287b20
    static void AssignProperty(GameCore::Definition::Building_TourismBomb_XP2 * building_TourismBomb_XP2, const GameCore::Definition::Building * buildingReference);
};

} // namespace xp2::GameCore::Definition
