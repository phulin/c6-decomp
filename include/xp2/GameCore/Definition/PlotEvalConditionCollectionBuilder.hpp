#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class PlotEvalConditionCollectionBuilder {
public:
    // XP2 declaration 0x22051b0
    static GameCore::Definition::PlotEvalCondition * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2205300
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2205310
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
