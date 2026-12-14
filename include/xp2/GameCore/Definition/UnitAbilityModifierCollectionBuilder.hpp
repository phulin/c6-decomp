#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class UnitAbilityModifierCollectionBuilder {
public:
    // XP2 declaration 0x221c460
    static GameCore::Definition::UnitAbilityModifier * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221c500
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221c510
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
