#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class ProjectVisualBuildingReferencePropertyBuilder : public ScalerPropertyBuilder<ProjectVisualBuildingReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Project * project, const GameCore::Definition::Building * visualBuildingReference);
};

} // namespace GameCore::Definition
