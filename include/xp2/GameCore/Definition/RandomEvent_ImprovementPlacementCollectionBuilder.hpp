#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class RandomEvent_ImprovementPlacementCollectionBuilder {
public:
    // XP2 declaration 0x2209410
    static GameCore::Definition::RandomEvent_ImprovementPlacement * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x22094b0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22094c0
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
