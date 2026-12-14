#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class RandomEvent_YieldCollectionBuilder {
public:
    // XP2 declaration 0x2209d40
    static GameCore::Definition::RandomEvent_Yield * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
