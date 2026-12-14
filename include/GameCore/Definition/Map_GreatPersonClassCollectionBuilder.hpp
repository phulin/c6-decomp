#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class Map_GreatPersonClassCollectionBuilder {
public:
    // XP2 declaration 0x2202460
    static GameCore::Definition::Map_GreatPersonClass * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
