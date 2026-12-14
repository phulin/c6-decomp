#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class MapCollectionBuilder {
public:
    // XP2 declaration 0x2201f10
    static GameCore::Definition::Map * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
