#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Building; }
namespace GameCore::Definition { class Project_XP2; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Project_XP2RequiredBuildingReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Project_XP2RequiredBuildingReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229bdf0
    static const char * GetPropertySql();
    // XP2 declaration 0x229be00
    static void AssignProperty(GameCore::Definition::Project_XP2 * project_XP2, const GameCore::Definition::Building * requiredBuildingReference);
};

} // namespace GameCore::Definition
