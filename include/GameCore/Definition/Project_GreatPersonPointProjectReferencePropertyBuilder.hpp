#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Project_GreatPersonPointProjectReferencePropertyBuilder : public ScalerPropertyBuilder<Project_GreatPersonPointProjectReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Project_GreatPersonPoint * project_GreatPersonPoint, const GameCore::Definition::Project * projectReference);
};

} // namespace GameCore::Definition
