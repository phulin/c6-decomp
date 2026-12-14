#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class Building_YieldDistrictCopyBuildingReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::Building_YieldDistrictCopyBuildingReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2287c80
    static const char * GetPropertySql();
    // XP2 declaration 0x2287cb0
    static void AssignProperty(GameCore::Definition::Building_YieldDistrictCopy * building_YieldDistrictCopy, const GameCore::Definition::Building * buildingReference);
};

} // namespace xp2::GameCore::Definition
