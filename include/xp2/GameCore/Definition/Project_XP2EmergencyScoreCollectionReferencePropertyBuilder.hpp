#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class Project_XP2EmergencyScoreCollectionReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::Project_XP2EmergencyScoreCollectionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyScoreSource>">> {
public:
    // XP2 declaration 0x229bdc0
    static const char * GetPropertySql();
    // XP2 declaration 0x229bdd0
    static void AssignProperty(GameCore::Definition::Project_XP2 * project_XP2, GameCore::Definition::EmergencyScoreSourceReferenceCollection && emergencyScoreCollectionReference);
};

} // namespace xp2::GameCore::Definition
