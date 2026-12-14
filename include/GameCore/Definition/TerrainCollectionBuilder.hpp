#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class TerrainCollectionBuilder {
public:
    // XP2 declaration 0x2219c40
    static GameCore::Definition::Terrain * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
