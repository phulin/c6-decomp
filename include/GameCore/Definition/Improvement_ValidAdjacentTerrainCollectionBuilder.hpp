#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class Improvement_ValidAdjacentTerrainCollectionBuilder {
public:
    // XP2 declaration 0x22006a0
    static GameCore::Definition::Improvement_ValidAdjacentTerrain * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
