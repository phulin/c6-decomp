#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class TerrainClassCollectionBuilder {
public:
    // XP2 declaration 0x2219f10
    static GameCore::Definition::TerrainClass * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
