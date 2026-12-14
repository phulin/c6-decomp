#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class ProjectPrereqProjectCollectionReferencePropertyBuilder : public CollectionPropertyBuilder<ProjectPrereqProjectCollectionReferencePropertyBuilder, ProjectPrereqReferenceCollection> {
public:
    // XP2 declaration 0x229b360
    static const char * GetPropertySql();
    // XP2 declaration 0x229b370
    static void AssignProperty(GameCore::Definition::Project * project, GameCore::Definition::ProjectPrereqReferenceCollection && prereqProjectCollectionReference);
};

} // namespace GameCore::Definition
