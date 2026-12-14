#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class ProjectPrereqResourceReferencePropertyBuilder : public ScalerPropertyBuilder<ProjectPrereqResourceReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Project * project, const GameCore::Definition::Resource * prereqResourceReference);
};

} // namespace GameCore::Definition
