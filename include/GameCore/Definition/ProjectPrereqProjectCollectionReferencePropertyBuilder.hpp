#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class ProjectPrereqProjectCollectionReferencePropertyBuilder : public CollectionPropertyBuilder<ProjectPrereqProjectCollectionReferencePropertyBuilder, ProjectPrereqReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Project * project, GameCore::Definition::ProjectPrereqReferenceCollection && prereqProjectCollectionReference);
};

} // namespace GameCore::Definition
