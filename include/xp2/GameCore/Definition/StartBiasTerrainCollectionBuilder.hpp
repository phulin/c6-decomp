#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class StartBiasTerrainCollectionBuilder {
public:
    // XP2 declaration 0x2217fe0
    static GameCore::Definition::StartBiasTerrain * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x22180a0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22180b0
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
