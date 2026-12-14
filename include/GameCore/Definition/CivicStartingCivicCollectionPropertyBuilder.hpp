#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class CivicStartingCivicCollectionPropertyBuilder : public CollectionPropertyBuilder<CivicStartingCivicCollectionPropertyBuilder, StartingCivicReferenceCollection> {
public:
    // XP2 declaration 0x2289240
    static const char * GetPropertySql();
    // XP2 declaration 0x22892d0
    static void AssignProperty(GameCore::Definition::Civic * civic, GameCore::Definition::StartingCivicReferenceCollection && startingCivicCollection);
};

} // namespace GameCore::Definition
