#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class Building_GreatPersonPointCollectionBuilder {
public:
    // XP2 declaration 0x21edd30
    static GameCore::Definition::Building_GreatPersonPoint * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21eddf0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21ede00
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
