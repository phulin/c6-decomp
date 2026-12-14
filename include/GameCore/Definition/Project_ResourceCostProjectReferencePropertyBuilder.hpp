#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Project_ResourceCostProjectReferencePropertyBuilder : public ScalerPropertyBuilder<Project_ResourceCostProjectReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Project_ResourceCost * project_ResourceCost, const GameCore::Definition::Project * projectReference);
};

} // namespace GameCore::Definition
