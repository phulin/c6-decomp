#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class BuildingStartingBuildingCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::BuildingStartingBuildingCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBuilding>">> {
public:
    // XP2 declaration 0x2285f70
    static const char * GetPropertySql();
    // XP2 declaration 0x2286000
    static void AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::StartingBuildingReferenceCollection && startingBuildingCollection);
};

} // namespace GameCore::Definition
