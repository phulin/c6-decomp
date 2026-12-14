#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class Building_ResourceCostCollectionBuilder {
public:
    // XP2 declaration 0x21ee140
    static GameCore::Definition::Building_ResourceCost * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21ee220
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21ee230
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
