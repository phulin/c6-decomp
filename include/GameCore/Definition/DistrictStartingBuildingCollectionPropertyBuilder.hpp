#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class DistrictStartingBuildingCollectionPropertyBuilder : public CollectionPropertyBuilder<DistrictStartingBuildingCollectionPropertyBuilder, StartingBuildingReferenceCollection> {
public:
    // XP2 declaration 0x228f580
    static const char * GetPropertySql();
    // XP2 declaration 0x228f590
    static void AssignProperty(GameCore::Definition::District * district, GameCore::Definition::StartingBuildingReferenceCollection && startingBuildingCollection);
};

} // namespace GameCore::Definition
