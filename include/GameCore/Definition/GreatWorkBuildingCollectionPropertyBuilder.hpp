#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class GreatWorkBuildingCollectionPropertyBuilder : public CollectionPropertyBuilder<GreatWorkBuildingCollectionPropertyBuilder, BuildingReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::GreatWork * greatWork, GameCore::Definition::BuildingReferenceCollection && buildingCollection);
};

} // namespace GameCore::Definition
