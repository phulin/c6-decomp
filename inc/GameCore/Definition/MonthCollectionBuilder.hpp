#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Month; }

namespace GameCore::Definition {

class MonthCollectionBuilder {
public:
    // XP2 declaration 0x2203440
    static GameCore::Definition::Month * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x22034e0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22034f0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
