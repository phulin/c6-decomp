#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Project_BuildingCost; }
namespace GameCore::Definition { class Project_XP2; }

#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/Project_BuildingCostReferenceCollection.hpp"

namespace GameCore::Definition {

class Project_XP2BuildingCostCollectionReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::Project_XP2BuildingCostCollectionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project_BuildingCost> > {
public:
    // XP2 declaration 0x229b9f0
    static const char * GetPropertySql();
    // XP2 declaration 0x229bab0
    static void AssignProperty(GameCore::Definition::Project_XP2 * project_XP2, GameCore::Definition::Project_BuildingCostReferenceCollection && buildingCostCollectionReference);
};

} // namespace GameCore::Definition
