#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class StrategyConditionCollectionBuilder {
public:
    // XP2 declaration 0x2218eb0
    static GameCore::Definition::StrategyCondition * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
