#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class Resource_SeaStrategicCollectionBuilder {
public:
    // XP2 declaration 0x2216250
    static GameCore::Definition::Resource_SeaStrategic * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x22164e0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22164f0
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
