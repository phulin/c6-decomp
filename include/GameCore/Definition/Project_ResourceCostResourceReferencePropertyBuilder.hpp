#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Project_ResourceCostResourceReferencePropertyBuilder : public ScalerPropertyBuilder<Project_ResourceCostResourceReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Project_ResourceCost * project_ResourceCost, const GameCore::Definition::Resource * resourceReference);
};

} // namespace GameCore::Definition
