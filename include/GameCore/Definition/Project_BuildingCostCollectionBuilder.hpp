#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class Project_BuildingCostCollectionBuilder {
public:
    // XP2 declaration 0x22068c0
    static GameCore::Definition::Project_BuildingCost * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
