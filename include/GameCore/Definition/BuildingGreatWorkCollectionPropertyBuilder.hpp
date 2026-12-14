#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class BuildingGreatWorkCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::BuildingGreatWorkCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_GreatWork>">> {
public:
    // XP2 declaration 0x22850b0
    static const char * GetPropertySql();
    // XP2 declaration 0x2285140
    static void AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::Building_GreatWorkReferenceCollection && greatWorkCollection);
};

} // namespace GameCore::Definition
