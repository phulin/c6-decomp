#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class Building_GreatWorkCollectionBuilder {
public:
    // XP2 declaration 0x21edef0
    static GameCore::Definition::Building_GreatWork * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21ee0d0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21ee0e0
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
