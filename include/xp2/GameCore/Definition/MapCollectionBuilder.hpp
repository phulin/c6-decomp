#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class MapCollectionBuilder {
public:
    // XP2 declaration 0x2201f10
    static GameCore::Definition::Map * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x22021c0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22021d0
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
