#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class RandomEvent_DamagedUnitCollectionBuilder {
public:
    // XP2 declaration 0x2209030
    static GameCore::Definition::RandomEvent_DamagedUnit * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
