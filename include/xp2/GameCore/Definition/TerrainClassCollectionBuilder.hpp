#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class TerrainClassCollectionBuilder {
public:
    // XP2 declaration 0x2219f10
    static GameCore::Definition::TerrainClass * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2219fc0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2219fd0
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
