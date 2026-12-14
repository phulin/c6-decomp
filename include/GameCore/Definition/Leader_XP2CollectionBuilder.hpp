#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class Leader_XP2CollectionBuilder {
public:
    // XP2 declaration 0x2201850
    static GameCore::Definition::Leader_XP2 * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
