#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class BuildingDependentBuildingCollectionPropertyBuilder : public CollectionPropertyBuilder<BuildingDependentBuildingCollectionPropertyBuilder, BuildingReferenceCollection> {
public:
    // XP2 declaration 0x2284a10
    static const char * GetPropertySql();
    // XP2 declaration 0x2284a50
    static void AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::BuildingReferenceCollection && dependentBuildingCollection);
};

} // namespace GameCore::Definition
