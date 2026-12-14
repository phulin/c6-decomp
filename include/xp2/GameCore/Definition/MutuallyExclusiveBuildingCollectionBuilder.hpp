#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class MutuallyExclusiveBuildingCollectionBuilder {
public:
    // XP2 declaration 0x2203540
    static GameCore::Definition::MutuallyExclusiveBuilding * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x22035e0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22035f0
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
