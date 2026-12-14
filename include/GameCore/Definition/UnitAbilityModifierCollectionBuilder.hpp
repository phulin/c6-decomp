#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class UnitAbilityModifierCollectionBuilder {
public:
    // XP2 declaration 0x221c460
    static GameCore::Definition::UnitAbilityModifier * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
