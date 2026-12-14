#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class DistrictBuildingCollectionReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::DistrictBuildingCollectionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>">> {
public:
    // XP2 declaration 0x228dc70
    static const char * GetPropertySql();
    // XP2 declaration 0x228dc80
    static void AssignProperty(GameCore::Definition::District * district, GameCore::Definition::BuildingReferenceCollection && buildingCollectionReference);
};

} // namespace xp2::GameCore::Definition
