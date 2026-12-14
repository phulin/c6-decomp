#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class CalendarCollectionBuilder {
public:
    // XP2 declaration 0x21eec60
    static GameCore::Definition::Calendar * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21eed20
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21eed30
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
