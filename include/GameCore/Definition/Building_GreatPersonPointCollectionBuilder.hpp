#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class Building_GreatPersonPointCollectionBuilder {
public:
    // XP2 declaration 0x21edd30
    static GameCore::Definition::Building_GreatPersonPoint * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
