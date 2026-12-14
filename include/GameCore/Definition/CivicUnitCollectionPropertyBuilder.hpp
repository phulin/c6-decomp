#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class CivicUnitCollectionPropertyBuilder : public CollectionPropertyBuilder<CivicUnitCollectionPropertyBuilder, UnitReferenceCollection> {
public:
    // XP2 declaration 0x22895c0
    static const char * GetPropertySql();
    // XP2 declaration 0x22895d0
    static void AssignProperty(GameCore::Definition::Civic * civic, GameCore::Definition::UnitReferenceCollection && unitCollection);
};

} // namespace GameCore::Definition
