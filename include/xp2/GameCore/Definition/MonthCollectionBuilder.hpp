#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class MonthCollectionBuilder {
public:
    // XP2 declaration 0x2203440
    static GameCore::Definition::Month * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x22034e0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22034f0
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
