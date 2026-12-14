#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class BuildingDependentBuildingCollectionPropertyBuilder : public CollectionPropertyBuilder<BuildingDependentBuildingCollectionPropertyBuilder, BuildingReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::BuildingReferenceCollection && dependentBuildingCollection);
};

} // namespace GameCore::Definition
