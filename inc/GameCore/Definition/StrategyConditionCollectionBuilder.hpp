#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class StrategyCondition; }

namespace GameCore::Definition {

class StrategyConditionCollectionBuilder {
public:
    // XP2 declaration 0x2218eb0
    static GameCore::Definition::StrategyCondition * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2219040
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2219050
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
