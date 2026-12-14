#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class CivicPrereqCivicCollectionPropertyBuilder : public CollectionPropertyBuilder<CivicPrereqCivicCollectionPropertyBuilder, CivicPrereqReferenceCollection> {
public:
    // XP2 declaration 0x2288ec0
    static const char * GetPropertySql();
    // XP2 declaration 0x2288f50
    static void AssignProperty(GameCore::Definition::Civic * civic, GameCore::Definition::CivicPrereqReferenceCollection && prereqCivicCollection);
};

} // namespace GameCore::Definition
