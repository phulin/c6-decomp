#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class GreatWorkYieldChangesPropertyBuilder : public CollectionPropertyBuilder<GreatWorkYieldChangesPropertyBuilder, GreatWork_YieldChangeReferenceCollection> {
public:
    // XP2 declaration 0x2296500
    static const char * GetPropertySql();
    // XP2 declaration 0x2296590
    static void AssignProperty(GameCore::Definition::GreatWork * greatWork, GameCore::Definition::GreatWork_YieldChangeReferenceCollection && yieldChanges);
};

} // namespace GameCore::Definition
