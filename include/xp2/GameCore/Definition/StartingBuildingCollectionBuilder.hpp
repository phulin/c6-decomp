#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class StartingBuildingCollectionBuilder {
public:
    // XP2 declaration 0x2218840
    static GameCore::Definition::StartingBuilding * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2218980
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2218990
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
