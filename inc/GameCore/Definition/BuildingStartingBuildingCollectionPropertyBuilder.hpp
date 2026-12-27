#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Building; }
namespace GameCore::Definition { class StartingBuilding; }

#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/StartingBuildingReferenceCollection.hpp"

namespace GameCore::Definition {

class BuildingStartingBuildingCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BuildingStartingBuildingCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBuilding> > {
public:
    // XP2 declaration 0x2285f70
    static const char * GetPropertySql();
    // XP2 declaration 0x2286000
    static void AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::StartingBuildingReferenceCollection && startingBuildingCollection);
};

} // namespace GameCore::Definition
