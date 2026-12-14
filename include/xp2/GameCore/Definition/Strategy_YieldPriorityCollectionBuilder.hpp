#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class Strategy_YieldPriorityCollectionBuilder {
public:
    // XP2 declaration 0x2219280
    static GameCore::Definition::Strategy_YieldPriority * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x22193c0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22193d0
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
