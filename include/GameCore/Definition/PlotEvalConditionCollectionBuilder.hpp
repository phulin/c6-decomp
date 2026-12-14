#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class PlotEvalConditionCollectionBuilder {
public:
    // XP2 declaration 0x22051b0
    static GameCore::Definition::PlotEvalCondition * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
