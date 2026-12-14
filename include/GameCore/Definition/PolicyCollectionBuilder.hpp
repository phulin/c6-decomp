#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class PolicyCollectionBuilder {
public:
    // XP2 declaration 0x22054c0
    static GameCore::Definition::Policy * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
