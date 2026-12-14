#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class EraStartingGovernmentCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::EraStartingGovernmentCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingGovernment>">> {
public:
    // XP2 declaration 0x2291dd0
    static const char * GetPropertySql();
    // XP2 declaration 0x2291e60
    static void AssignProperty(GameCore::Definition::Era * era, GameCore::Definition::StartingGovernmentReferenceCollection && startingGovernmentCollection);
};

} // namespace xp2::GameCore::Definition
