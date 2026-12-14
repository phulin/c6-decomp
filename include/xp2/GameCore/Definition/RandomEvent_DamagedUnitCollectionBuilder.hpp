#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class RandomEvent_DamagedUnitCollectionBuilder {
public:
    // XP2 declaration 0x2209030
    static GameCore::Definition::RandomEvent_DamagedUnit * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x22090d0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22090e0
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
