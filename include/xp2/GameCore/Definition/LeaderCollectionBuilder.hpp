#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class LeaderCollectionBuilder {
public:
    // XP2 declaration 0x2201490
    static GameCore::Definition::Leader * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2201640
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2201650
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
