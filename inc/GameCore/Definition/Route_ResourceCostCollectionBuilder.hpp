#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Route_ResourceCost; }

namespace GameCore::Definition {

class Route_ResourceCostCollectionBuilder {
public:
    // XP2 declaration 0x2216b20
    static GameCore::Definition::Route_ResourceCost * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2216be0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2216bf0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
