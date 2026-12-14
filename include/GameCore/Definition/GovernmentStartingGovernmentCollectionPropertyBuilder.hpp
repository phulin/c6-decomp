#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class GovernmentStartingGovernmentCollectionPropertyBuilder : public CollectionPropertyBuilder<GovernmentStartingGovernmentCollectionPropertyBuilder, StartingGovernmentReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Government * government, GameCore::Definition::StartingGovernmentReferenceCollection && startingGovernmentCollection);
};

} // namespace GameCore::Definition
