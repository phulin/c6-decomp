#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Project_XP2RequiredBuildingReferencePropertyBuilder : public ScalerPropertyBuilder<Project_XP2RequiredBuildingReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Project_XP2 * project_XP2, const GameCore::Definition::Building * requiredBuildingReference);
};

} // namespace GameCore::Definition
