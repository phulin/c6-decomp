#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class Project_ResourceCostCollectionBuilder {
public:
    // XP2 declaration 0x2206e00
    static GameCore::Definition::Project_ResourceCost * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
