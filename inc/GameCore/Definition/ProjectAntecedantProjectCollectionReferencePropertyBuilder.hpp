#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Project; }
namespace GameCore::Definition { class ProjectPrereq; }

#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/ProjectPrereqReferenceCollection.hpp"

namespace GameCore::Definition {

class ProjectAntecedantProjectCollectionReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ProjectAntecedantProjectCollectionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ProjectPrereq> > {
public:
    // XP2 declaration 0x229abe0
    static const char * GetPropertySql();
    // XP2 declaration 0x229ac90
    static void AssignProperty(GameCore::Definition::Project * project, GameCore::Definition::ProjectPrereqReferenceCollection && antecedantProjectCollectionReference);
};

} // namespace GameCore::Definition
