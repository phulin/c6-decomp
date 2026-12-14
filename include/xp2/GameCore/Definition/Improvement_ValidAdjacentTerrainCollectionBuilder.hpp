#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class Improvement_ValidAdjacentTerrainCollectionBuilder {
public:
    // XP2 declaration 0x22006a0
    static GameCore::Definition::Improvement_ValidAdjacentTerrain * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2200740
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2200750
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
