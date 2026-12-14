#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class ProjectPrereqTechReferencePropertyBuilder : public ScalerPropertyBuilder<ProjectPrereqTechReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Project * project, const GameCore::Definition::Technology * prereqTechReference);
};

} // namespace GameCore::Definition
