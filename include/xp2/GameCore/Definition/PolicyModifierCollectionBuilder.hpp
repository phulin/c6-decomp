#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class PolicyModifierCollectionBuilder {
public:
    // XP2 declaration 0x2205770
    static GameCore::Definition::PolicyModifier * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2205810
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2205820
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
