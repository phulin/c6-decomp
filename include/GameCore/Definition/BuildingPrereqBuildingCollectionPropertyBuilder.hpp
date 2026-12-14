#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class BuildingPrereqBuildingCollectionPropertyBuilder : public CollectionPropertyBuilder<BuildingPrereqBuildingCollectionPropertyBuilder, BuildingReferenceCollection> {
public:
    // XP2 declaration 0x22857b0
    static const char * GetPropertySql();
    // XP2 declaration 0x22857c0
    static void AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::BuildingReferenceCollection && prereqBuildingCollection);
};

} // namespace GameCore::Definition
