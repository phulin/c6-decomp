#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class Route_XP2CollectionBuilder {
public:
    // XP2 declaration 0x2216da0
    static GameCore::Definition::Route_XP2 * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
