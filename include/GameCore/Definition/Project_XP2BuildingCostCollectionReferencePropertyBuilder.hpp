#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class Project_XP2BuildingCostCollectionReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::Project_XP2BuildingCostCollectionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project_BuildingCost>">> {
public:
    // XP2 declaration 0x229b9f0
    static const char * GetPropertySql();
    // XP2 declaration 0x229bab0
    static void AssignProperty(GameCore::Definition::Project_XP2 * project_XP2, GameCore::Definition::Project_BuildingCostReferenceCollection && buildingCostCollectionReference);
};

} // namespace GameCore::Definition
