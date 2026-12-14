#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class PolicyCollectionBuilder {
public:
    // XP2 declaration 0x22054c0
    static GameCore::Definition::Policy * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x22056d0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22056e0
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
