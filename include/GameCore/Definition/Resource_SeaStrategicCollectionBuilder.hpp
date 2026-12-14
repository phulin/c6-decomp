#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class Resource_SeaStrategicCollectionBuilder {
public:
    // XP2 declaration 0x2216250
    static GameCore::Definition::Resource_SeaStrategic * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
