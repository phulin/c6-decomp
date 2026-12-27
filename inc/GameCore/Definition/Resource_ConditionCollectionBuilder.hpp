#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Resource_Condition; }

namespace GameCore::Definition {

class Resource_ConditionCollectionBuilder {
public:
    // XP2 declaration 0x22159c0
    static GameCore::Definition::Resource_Condition * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2215a60
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2215a70
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
