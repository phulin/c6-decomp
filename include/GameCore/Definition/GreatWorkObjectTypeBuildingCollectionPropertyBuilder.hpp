#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class GreatWorkObjectTypeBuildingCollectionPropertyBuilder : public CollectionPropertyBuilder<GreatWorkObjectTypeBuildingCollectionPropertyBuilder, BuildingReferenceCollection> {
public:
    // XP2 declaration 0x2296880
    static const char * GetPropertySql();
    // XP2 declaration 0x22968b0
    static void AssignProperty(GameCore::Definition::GreatWorkObjectType * greatWorkObjectType, GameCore::Definition::BuildingReferenceCollection && buildingCollection);
};

} // namespace GameCore::Definition
