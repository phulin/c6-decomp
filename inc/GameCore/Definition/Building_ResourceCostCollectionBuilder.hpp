#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Building_ResourceCost; }

namespace GameCore::Definition {

class Building_ResourceCostCollectionBuilder {
public:
    // XP2 declaration 0x21ee140
    static GameCore::Definition::Building_ResourceCost * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21ee220
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21ee230
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
