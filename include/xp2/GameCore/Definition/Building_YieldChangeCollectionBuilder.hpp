#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class Building_YieldChangeCollectionBuilder {
public:
    // XP2 declaration 0x21ee6b0
    static GameCore::Definition::Building_YieldChange * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21ee770
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21ee780
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
