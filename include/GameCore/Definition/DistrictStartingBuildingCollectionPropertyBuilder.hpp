#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class DistrictStartingBuildingCollectionPropertyBuilder : public CollectionPropertyBuilder<DistrictStartingBuildingCollectionPropertyBuilder, StartingBuildingReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::District * district, GameCore::Definition::StartingBuildingReferenceCollection && startingBuildingCollection);
};

} // namespace GameCore::Definition
