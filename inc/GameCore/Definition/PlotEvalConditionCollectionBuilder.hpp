#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class PlotEvalCondition; }

namespace GameCore::Definition {

class PlotEvalConditionCollectionBuilder {
public:
    // XP2 declaration 0x22051b0
    static GameCore::Definition::PlotEvalCondition * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2205300
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2205310
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
