#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class GreatWorkBuildingCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::GreatWorkBuildingCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>">> {
public:
    // XP2 declaration 0x2296420
    static const char * GetPropertySql();
    // XP2 declaration 0x2296450
    static void AssignProperty(GameCore::Definition::GreatWork * greatWork, GameCore::Definition::BuildingReferenceCollection && buildingCollection);
};

} // namespace GameCore::Definition
