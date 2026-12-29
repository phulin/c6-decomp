#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Building; }
namespace GameCore::Definition { class BuildingReplace; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class BuildingReplaceBaseBuildingReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BuildingReplaceBaseBuildingReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2287500
    static const char * GetPropertySql();
    // XP2 declaration 0x2287530
    static void AssignProperty(GameCore::Definition::BuildingReplace * buildingReplace, const GameCore::Definition::Building * baseBuildingReference);
};

} // namespace GameCore::Definition
