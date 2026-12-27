#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Project_ResourceCost; }

namespace GameCore::Definition {

class Project_ResourceCostCollectionBuilder {
public:
    // XP2 declaration 0x2206e00
    static GameCore::Definition::Project_ResourceCost * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2206ec0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2206ed0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
