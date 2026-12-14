#pragma once

#include "XP2/Types.hpp"

namespace GameCore::Definition {

class Project_ResourceCostCollectionBuilder {
public:
    static GameCore::Definition::Project_ResourceCost * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
