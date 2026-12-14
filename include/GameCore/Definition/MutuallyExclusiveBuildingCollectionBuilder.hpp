#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class MutuallyExclusiveBuildingCollectionBuilder {
public:
    // XP2 declaration 0x2203540
    static GameCore::Definition::MutuallyExclusiveBuilding * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
