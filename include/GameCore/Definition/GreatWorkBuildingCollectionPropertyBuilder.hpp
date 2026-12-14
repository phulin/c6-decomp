#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class GreatWorkBuildingCollectionPropertyBuilder : public CollectionPropertyBuilder<GreatWorkBuildingCollectionPropertyBuilder, BuildingReferenceCollection> {
public:
    // XP2 declaration 0x2296420
    static const char * GetPropertySql();
    // XP2 declaration 0x2296450
    static void AssignProperty(GameCore::Definition::GreatWork * greatWork, GameCore::Definition::BuildingReferenceCollection && buildingCollection);
};

} // namespace GameCore::Definition
