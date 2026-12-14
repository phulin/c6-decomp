#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class Project_XP2EmergencyScoreCollectionReferencePropertyBuilder : public CollectionPropertyBuilder<Project_XP2EmergencyScoreCollectionReferencePropertyBuilder, EmergencyScoreSourceReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Project_XP2 * project_XP2, GameCore::Definition::EmergencyScoreSourceReferenceCollection && emergencyScoreCollectionReference);
};

} // namespace GameCore::Definition
