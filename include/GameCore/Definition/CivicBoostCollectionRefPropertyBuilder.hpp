#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class CivicBoostCollectionRefPropertyBuilder : public CollectionPropertyBuilder<CivicBoostCollectionRefPropertyBuilder, BoostReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Civic * civic, GameCore::Definition::BoostReferenceCollection && boostCollectionRef);
};

} // namespace GameCore::Definition
