#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class ProjectPrereqDistrictReferencePropertyBuilder : public ScalerPropertyBuilder<ProjectPrereqDistrictReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Project * project, const GameCore::Definition::District * prereqDistrictReference);
};

} // namespace GameCore::Definition
