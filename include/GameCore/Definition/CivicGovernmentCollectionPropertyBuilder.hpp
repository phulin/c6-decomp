#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class CivicGovernmentCollectionPropertyBuilder : public CollectionPropertyBuilder<CivicGovernmentCollectionPropertyBuilder, GovernmentReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Civic * civic, GameCore::Definition::GovernmentReferenceCollection && governmentCollection);
};

} // namespace GameCore::Definition
