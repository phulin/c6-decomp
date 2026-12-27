#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Technology; }

namespace GameCore::Definition {

class TechnologyCollectionBuilder {
public:
    // XP2 declaration 0x2219660
    static GameCore::Definition::Technology * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x22198c0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22198d0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
