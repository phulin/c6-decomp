#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Terrain_YieldChange; }

namespace GameCore::Definition {

class Terrain_YieldChangeCollectionBuilder {
public:
    // XP2 declaration 0x221a060
    static GameCore::Definition::Terrain_YieldChange * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221a120
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221a130
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
