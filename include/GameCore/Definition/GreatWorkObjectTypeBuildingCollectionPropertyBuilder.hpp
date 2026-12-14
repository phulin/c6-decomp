#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class GreatWorkObjectTypeBuildingCollectionPropertyBuilder : public CollectionPropertyBuilder<GreatWorkObjectTypeBuildingCollectionPropertyBuilder, BuildingReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::GreatWorkObjectType * greatWorkObjectType, GameCore::Definition::BuildingReferenceCollection && buildingCollection);
};

} // namespace GameCore::Definition
