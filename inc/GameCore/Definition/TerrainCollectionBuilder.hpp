#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Terrain; }

namespace GameCore::Definition {

class TerrainCollectionBuilder {
public:
    // XP2 declaration 0x2219c40
    static GameCore::Definition::Terrain * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2219e70
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2219e80
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
