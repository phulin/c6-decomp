#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class Strategy_YieldPriorityCollectionBuilder {
public:
    // XP2 declaration 0x2219280
    static GameCore::Definition::Strategy_YieldPriority * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
