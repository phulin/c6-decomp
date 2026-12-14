#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class RouteCollectionBuilder {
public:
    // XP2 declaration 0x2216920
    static GameCore::Definition::Route * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
