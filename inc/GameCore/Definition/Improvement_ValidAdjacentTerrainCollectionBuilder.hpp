#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Improvement_ValidAdjacentTerrain; }

namespace GameCore::Definition {

class Improvement_ValidAdjacentTerrainCollectionBuilder {
public:
    // XP2 declaration 0x22006a0
    static GameCore::Definition::Improvement_ValidAdjacentTerrain * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2200740
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2200750
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
