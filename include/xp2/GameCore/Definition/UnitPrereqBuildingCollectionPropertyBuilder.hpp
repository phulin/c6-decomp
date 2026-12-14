#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class UnitPrereqBuildingCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::UnitPrereqBuildingCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>">> {
public:
    // XP2 declaration 0x2324400
    static const char * GetPropertySql();
    // XP2 declaration 0x2324410
    static void AssignProperty(GameCore::Definition::Unit * unit, GameCore::Definition::BuildingReferenceCollection && prereqBuildingCollection);
};

} // namespace xp2::GameCore::Definition
