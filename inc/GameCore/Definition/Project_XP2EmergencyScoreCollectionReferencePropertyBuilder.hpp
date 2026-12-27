#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class EmergencyScoreSource; }
namespace GameCore::Definition { class Project_XP2; }

#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/EmergencyScoreSourceReferenceCollection.hpp"

namespace GameCore::Definition {

class Project_XP2EmergencyScoreCollectionReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::Project_XP2EmergencyScoreCollectionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyScoreSource> > {
public:
    // XP2 declaration 0x229bdc0
    static const char * GetPropertySql();
    // XP2 declaration 0x229bdd0
    static void AssignProperty(GameCore::Definition::Project_XP2 * project_XP2, GameCore::Definition::EmergencyScoreSourceReferenceCollection && emergencyScoreCollectionReference);
};

} // namespace GameCore::Definition
