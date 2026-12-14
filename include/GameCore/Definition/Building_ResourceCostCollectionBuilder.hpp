#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class Building_ResourceCostCollectionBuilder {
public:
    // XP2 declaration 0x21ee140
    static GameCore::Definition::Building_ResourceCost * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
