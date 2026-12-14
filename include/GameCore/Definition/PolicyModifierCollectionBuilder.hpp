#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class PolicyModifierCollectionBuilder {
public:
    // XP2 declaration 0x2205770
    static GameCore::Definition::PolicyModifier * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
