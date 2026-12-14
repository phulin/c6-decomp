#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class Project_XP2BuildingCostCollectionReferencePropertyBuilder : public CollectionPropertyBuilder<Project_XP2BuildingCostCollectionReferencePropertyBuilder, Project_BuildingCostReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Project_XP2 * project_XP2, GameCore::Definition::Project_BuildingCostReferenceCollection && buildingCostCollectionReference);
};

} // namespace GameCore::Definition
