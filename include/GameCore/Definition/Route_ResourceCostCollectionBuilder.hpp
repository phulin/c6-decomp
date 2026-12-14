#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class Route_ResourceCostCollectionBuilder {
public:
    // XP2 declaration 0x2216b20
    static GameCore::Definition::Route_ResourceCost * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
