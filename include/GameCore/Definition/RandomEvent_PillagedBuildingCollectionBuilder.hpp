#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class RandomEvent_PillagedBuildingCollectionBuilder {
public:
    // XP2 declaration 0x2209840
    static GameCore::Definition::RandomEvent_PillagedBuilding * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
