#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class DistrictBuildingCollectionReferencePropertyBuilder : public CollectionPropertyBuilder<DistrictBuildingCollectionReferencePropertyBuilder, BuildingReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::District * district, GameCore::Definition::BuildingReferenceCollection && buildingCollectionReference);
};

} // namespace GameCore::Definition
