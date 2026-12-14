#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class Building_GreatWorkCollectionBuilder {
public:
    // XP2 declaration 0x21edef0
    static GameCore::Definition::Building_GreatWork * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
