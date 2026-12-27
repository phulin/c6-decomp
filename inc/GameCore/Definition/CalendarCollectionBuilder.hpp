#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Calendar; }

namespace GameCore::Definition {

class CalendarCollectionBuilder {
public:
    // XP2 declaration 0x21eec60
    static GameCore::Definition::Calendar * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21eed20
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21eed30
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
