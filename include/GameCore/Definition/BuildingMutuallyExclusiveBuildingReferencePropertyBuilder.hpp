#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class BuildingMutuallyExclusiveBuildingReferencePropertyBuilder : public CollectionPropertyBuilder<BuildingMutuallyExclusiveBuildingReferencePropertyBuilder, MutuallyExclusiveBuildingReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::MutuallyExclusiveBuildingReferenceCollection && mutuallyExclusiveBuildingReference);
};

} // namespace GameCore::Definition
