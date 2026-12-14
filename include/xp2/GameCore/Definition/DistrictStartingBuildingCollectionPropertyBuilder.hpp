#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class DistrictStartingBuildingCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::DistrictStartingBuildingCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBuilding>">> {
public:
    // XP2 declaration 0x228f580
    static const char * GetPropertySql();
    // XP2 declaration 0x228f590
    static void AssignProperty(GameCore::Definition::District * district, GameCore::Definition::StartingBuildingReferenceCollection && startingBuildingCollection);
};

} // namespace xp2::GameCore::Definition
