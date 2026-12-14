#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class Project_BuildingCostCollectionBuilder {
public:
    // XP2 declaration 0x22068c0
    static GameCore::Definition::Project_BuildingCost * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2206960
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2206970
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
