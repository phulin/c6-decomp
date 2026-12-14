#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class ProjectAntecedantProjectCollectionReferencePropertyBuilder : public CollectionPropertyBuilder<ProjectAntecedantProjectCollectionReferencePropertyBuilder, ProjectPrereqReferenceCollection> {
public:
    // XP2 declaration 0x229abe0
    static const char * GetPropertySql();
    // XP2 declaration 0x229ac90
    static void AssignProperty(GameCore::Definition::Project * project, GameCore::Definition::ProjectPrereqReferenceCollection && antecedantProjectCollectionReference);
};

} // namespace GameCore::Definition
