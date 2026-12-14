#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class Improvement_ValidTerrainCollectionBuilder {
public:
    // XP2 declaration 0x2200d80
    static GameCore::Definition::Improvement_ValidTerrain * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
