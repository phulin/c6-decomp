#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class BuildingMutuallyExclusiveBuildingReferencePropertyBuilder : public CollectionPropertyBuilder<BuildingMutuallyExclusiveBuildingReferencePropertyBuilder, MutuallyExclusiveBuildingReferenceCollection> {
public:
    // XP2 declaration 0x2285430
    static const char * GetPropertySql();
    // XP2 declaration 0x22854c0
    static void AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::MutuallyExclusiveBuildingReferenceCollection && mutuallyExclusiveBuildingReference);
};

} // namespace GameCore::Definition
