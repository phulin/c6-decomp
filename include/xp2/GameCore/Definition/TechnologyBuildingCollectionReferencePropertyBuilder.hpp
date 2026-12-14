#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class TechnologyBuildingCollectionReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::TechnologyBuildingCollectionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>">> {
public:
    // XP2 declaration 0x2321f00
    static const char * GetPropertySql();
    // XP2 declaration 0x2321f10
    static void AssignProperty(GameCore::Definition::Technology * technology, GameCore::Definition::BuildingReferenceCollection && buildingCollectionReference);
};

} // namespace xp2::GameCore::Definition
