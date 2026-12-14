#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class TraitModifierCollectionBuilder {
public:
    // XP2 declaration 0x221a3e0
    static GameCore::Definition::TraitModifier * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221a480
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221a490
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
