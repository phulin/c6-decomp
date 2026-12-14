#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class RandomEvent_PillagedBuildingCollectionBuilder {
public:
    // XP2 declaration 0x2209840
    static GameCore::Definition::RandomEvent_PillagedBuilding * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x22098e0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22098f0
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
