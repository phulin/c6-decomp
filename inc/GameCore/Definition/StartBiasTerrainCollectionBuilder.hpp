#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class StartBiasTerrain; }

namespace GameCore::Definition {

class StartBiasTerrainCollectionBuilder {
public:
    // XP2 declaration 0x2217fe0
    static GameCore::Definition::StartBiasTerrain * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x22180a0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22180b0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
