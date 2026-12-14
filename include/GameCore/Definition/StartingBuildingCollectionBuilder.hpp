#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class StartingBuildingCollectionBuilder {
public:
    // XP2 declaration 0x2218840
    static GameCore::Definition::StartingBuilding * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
