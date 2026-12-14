#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class BuildingReplaceReplacementBuildingReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::BuildingReplaceReplacementBuildingReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2287550
    static const char * GetPropertySql();
    // XP2 declaration 0x2287560
    static void AssignProperty(GameCore::Definition::BuildingReplace * buildingReplace, const GameCore::Definition::Building * replacementBuildingReference);
};

} // namespace xp2::GameCore::Definition
