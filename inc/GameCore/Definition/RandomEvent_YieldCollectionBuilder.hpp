#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class RandomEvent_Yield; }

namespace GameCore::Definition {

class RandomEvent_YieldCollectionBuilder {
public:
    // XP2 declaration 0x2209d40
    static GameCore::Definition::RandomEvent_Yield * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2209ed0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2209ee0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
