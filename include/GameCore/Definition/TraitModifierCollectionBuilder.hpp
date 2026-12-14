#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class TraitModifierCollectionBuilder {
public:
    // XP2 declaration 0x221a3e0
    static GameCore::Definition::TraitModifier * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
