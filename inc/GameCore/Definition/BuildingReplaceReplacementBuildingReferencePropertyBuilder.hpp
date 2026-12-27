#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Building; }
namespace GameCore::Definition { class BuildingReplace; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class BuildingReplaceReplacementBuildingReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BuildingReplaceReplacementBuildingReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2287550
    static const char * GetPropertySql();
    // XP2 declaration 0x2287560
    static void AssignProperty(GameCore::Definition::BuildingReplace * buildingReplace, const GameCore::Definition::Building * replacementBuildingReference);
};

} // namespace GameCore::Definition
