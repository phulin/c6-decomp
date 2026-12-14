#pragma once

#include "XP2/Types.hpp"

namespace GameCore::Definition {

class Building_ResourceCostCollectionBuilder {
public:
    static GameCore::Definition::Building_ResourceCost * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
