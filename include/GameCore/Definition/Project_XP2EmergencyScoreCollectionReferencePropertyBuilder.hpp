#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class Project_XP2EmergencyScoreCollectionReferencePropertyBuilder : public CollectionPropertyBuilder<Project_XP2EmergencyScoreCollectionReferencePropertyBuilder, EmergencyScoreSourceReferenceCollection> {
public:
    // XP2 declaration 0x229bdc0
    static const char * GetPropertySql();
    // XP2 declaration 0x229bdd0
    static void AssignProperty(GameCore::Definition::Project_XP2 * project_XP2, GameCore::Definition::EmergencyScoreSourceReferenceCollection && emergencyScoreCollectionReference);
};

} // namespace GameCore::Definition
