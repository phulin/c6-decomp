#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class RandomEvent_YieldCollectionBuilder {
public:
    // XP2 declaration 0x2209d40
    static GameCore::Definition::RandomEvent_Yield * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2209ed0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2209ee0
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
