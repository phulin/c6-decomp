#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class ProjectAntecedantProjectCollectionReferencePropertyBuilder : public CollectionPropertyBuilder<ProjectAntecedantProjectCollectionReferencePropertyBuilder, ProjectPrereqReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Project * project, GameCore::Definition::ProjectPrereqReferenceCollection && antecedantProjectCollectionReference);
};

} // namespace GameCore::Definition
