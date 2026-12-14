#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class Route_ValidBuildUnitCollectionBuilder {
public:
    // XP2 declaration 0x2216c40
    static GameCore::Definition::Route_ValidBuildUnit * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2216ce0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2216cf0
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
