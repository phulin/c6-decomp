#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Building; }
namespace GameCore::Definition { class Building_YieldDistrictCopy; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class Building_YieldDistrictCopyBuildingReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Building_YieldDistrictCopyBuildingReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2287c80
    static const char * GetPropertySql();
    // XP2 declaration 0x2287cb0
    static void AssignProperty(GameCore::Definition::Building_YieldDistrictCopy * building_YieldDistrictCopy, const GameCore::Definition::Building * buildingReference);
};

} // namespace GameCore::Definition
