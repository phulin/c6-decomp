#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class RandomEvent_TerrainCollectionBuilder {
public:
    static GameCore::Definition::RandomEvent_Terrain * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
