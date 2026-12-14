#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class EraStartingTechnologyBoostedCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::EraStartingTechnologyBoostedCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBoostedTechnology>">> {
public:
    // XP2 declaration 0x2292150
    static const char * GetPropertySql();
    // XP2 declaration 0x22921e0
    static void AssignProperty(GameCore::Definition::Era * era, GameCore::Definition::StartingBoostedTechnologyReferenceCollection && startingTechnologyBoostedCollection);
};

} // namespace xp2::GameCore::Definition
