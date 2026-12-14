#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class ProjectAntecedantProjectCollectionReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::ProjectAntecedantProjectCollectionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ProjectPrereq>">> {
public:
    // XP2 declaration 0x229abe0
    static const char * GetPropertySql();
    // XP2 declaration 0x229ac90
    static void AssignProperty(GameCore::Definition::Project * project, GameCore::Definition::ProjectPrereqReferenceCollection && antecedantProjectCollectionReference);
};

} // namespace xp2::GameCore::Definition
