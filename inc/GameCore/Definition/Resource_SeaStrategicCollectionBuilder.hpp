#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Resource_SeaStrategic; }

namespace GameCore::Definition {

class Resource_SeaStrategicCollectionBuilder {
public:
    // XP2 declaration 0x2216250
    static GameCore::Definition::Resource_SeaStrategic * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x22164e0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22164f0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
