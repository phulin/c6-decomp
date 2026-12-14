#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class ProjectPrereqCivicReferencePropertyBuilder : public ScalerPropertyBuilder<ProjectPrereqCivicReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Project * project, const GameCore::Definition::Civic * prereqCivicReference);
};

} // namespace GameCore::Definition
