#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Improvement_ValidTerrain; }

namespace GameCore::Definition {

class Improvement_ValidTerrainCollectionBuilder {
public:
    // XP2 declaration 0x2200d80
    static GameCore::Definition::Improvement_ValidTerrain * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2200ea0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2200eb0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
