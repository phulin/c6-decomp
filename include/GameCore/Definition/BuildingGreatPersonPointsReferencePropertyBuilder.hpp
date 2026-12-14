#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class BuildingGreatPersonPointsReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::BuildingGreatPersonPointsReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_GreatPersonPoint>">> {
public:
    // XP2 declaration 0x2284d30
    static const char * GetPropertySql();
    // XP2 declaration 0x2284dc0
    static void AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::Building_GreatPersonPointReferenceCollection && greatPersonPointsReference);
};

} // namespace GameCore::Definition
