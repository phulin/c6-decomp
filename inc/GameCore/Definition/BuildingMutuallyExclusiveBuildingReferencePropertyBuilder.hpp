#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Building; }
namespace GameCore::Definition { class MutuallyExclusiveBuilding; }

#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/MutuallyExclusiveBuildingReferenceCollection.hpp"

namespace GameCore::Definition {

class BuildingMutuallyExclusiveBuildingReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BuildingMutuallyExclusiveBuildingReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MutuallyExclusiveBuilding> > {
public:
    // XP2 declaration 0x2285430
    static const char * GetPropertySql();
    // XP2 declaration 0x22854c0
    static void AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::MutuallyExclusiveBuildingReferenceCollection && mutuallyExclusiveBuildingReference);
};

} // namespace GameCore::Definition
