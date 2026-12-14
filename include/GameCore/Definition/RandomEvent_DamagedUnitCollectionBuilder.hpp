#pragma once

#include "XP2/Types.hpp"

namespace GameCore::Definition {

class RandomEvent_DamagedUnitCollectionBuilder {
public:
    static GameCore::Definition::RandomEvent_DamagedUnit * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
