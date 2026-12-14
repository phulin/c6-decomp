#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class BuildingReplaceBaseBuildingReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::BuildingReplaceBaseBuildingReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2287500
    static const char * GetPropertySql();
    // XP2 declaration 0x2287530
    static void AssignProperty(GameCore::Definition::BuildingReplace * buildingReplace, const GameCore::Definition::Building * baseBuildingReference);
};

} // namespace GameCore::Definition
