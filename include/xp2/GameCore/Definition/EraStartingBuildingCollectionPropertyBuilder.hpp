#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class EraStartingBuildingCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::EraStartingBuildingCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBuilding>">> {
public:
    // XP2 declaration 0x2291670
    static const char * GetPropertySql();
    // XP2 declaration 0x2291680
    static void AssignProperty(GameCore::Definition::Era * era, GameCore::Definition::StartingBuildingReferenceCollection && startingBuildingCollection);
};

} // namespace xp2::GameCore::Definition
