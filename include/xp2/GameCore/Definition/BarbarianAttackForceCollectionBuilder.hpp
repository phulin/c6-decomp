#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class BarbarianAttackForceCollectionBuilder {
public:
    // XP2 declaration 0x21e96a0
    static GameCore::Definition::BarbarianAttackForce * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21e9950
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21e9960
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
