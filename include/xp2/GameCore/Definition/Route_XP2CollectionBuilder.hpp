#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class Route_XP2CollectionBuilder {
public:
    // XP2 declaration 0x2216da0
    static GameCore::Definition::Route_XP2 * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2216ea0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2216eb0
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
