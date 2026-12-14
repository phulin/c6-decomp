#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class Map_GreatPersonClassCollectionBuilder {
public:
    // XP2 declaration 0x2202460
    static GameCore::Definition::Map_GreatPersonClass * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2202570
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2202580
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
