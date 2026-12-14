#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class GovernmentStartingGovernmentCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::GovernmentStartingGovernmentCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingGovernment>">> {
public:
    // XP2 declaration 0x2294da0
    static const char * GetPropertySql();
    // XP2 declaration 0x2294db0
    static void AssignProperty(GameCore::Definition::Government * government, GameCore::Definition::StartingGovernmentReferenceCollection && startingGovernmentCollection);
};

} // namespace xp2::GameCore::Definition
