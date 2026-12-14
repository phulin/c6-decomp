#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class Route_ResourceCostCollectionBuilder {
public:
    // XP2 declaration 0x2216b20
    static GameCore::Definition::Route_ResourceCost * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2216be0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2216bf0
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
