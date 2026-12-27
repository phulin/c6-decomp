#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class RandomEvent_Terrain; }

namespace GameCore::Definition {

class RandomEvent_TerrainCollectionBuilder {
public:
    // XP2 declaration 0x2209bc0
    static GameCore::Definition::RandomEvent_Terrain * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2209c60
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2209c70
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
