#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class CivicBuildingCollectionReferencePropertyBuilder : public CollectionPropertyBuilder<CivicBuildingCollectionReferencePropertyBuilder, BuildingReferenceCollection> {
public:
    // XP2 declaration 0x22880c0
    static const char * GetPropertySql();
    // XP2 declaration 0x22880d0
    static void AssignProperty(GameCore::Definition::Civic * civic, GameCore::Definition::BuildingReferenceCollection && buildingCollectionReference);
};

} // namespace GameCore::Definition
