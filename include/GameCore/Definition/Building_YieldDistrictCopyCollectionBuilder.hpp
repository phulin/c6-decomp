#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class Building_YieldDistrictCopyCollectionBuilder {
public:
    // XP2 declaration 0x21ee950
    static GameCore::Definition::Building_YieldDistrictCopy * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
