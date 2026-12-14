#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class UnitAbilityCollectionBuilder {
public:
    // XP2 declaration 0x221c2a0
    static GameCore::Definition::UnitAbility * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
