#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class ProjectPrereqProjectCollectionReferencePropertyBuilder : public CollectionPropertyBuilder<ProjectPrereqProjectCollectionReferencePropertyBuilder, ProjectPrereqReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Project * project, GameCore::Definition::ProjectPrereqReferenceCollection && prereqProjectCollectionReference);
};

} // namespace GameCore::Definition
