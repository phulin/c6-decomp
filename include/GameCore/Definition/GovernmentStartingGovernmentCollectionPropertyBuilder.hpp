#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class GovernmentStartingGovernmentCollectionPropertyBuilder : public CollectionPropertyBuilder<GovernmentStartingGovernmentCollectionPropertyBuilder, StartingGovernmentReferenceCollection> {
public:
    // XP2 declaration 0x2294da0
    static const char * GetPropertySql();
    // XP2 declaration 0x2294db0
    static void AssignProperty(GameCore::Definition::Government * government, GameCore::Definition::StartingGovernmentReferenceCollection && startingGovernmentCollection);
};

} // namespace GameCore::Definition
