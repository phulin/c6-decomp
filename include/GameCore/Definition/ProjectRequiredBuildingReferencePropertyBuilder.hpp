#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class ProjectRequiredBuildingReferencePropertyBuilder : public ScalerPropertyBuilder<ProjectRequiredBuildingReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Project * project, const GameCore::Definition::Building * requiredBuildingReference);
};

} // namespace GameCore::Definition
