#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class MutuallyExclusiveDistrictCollectionBuilder {
public:
    // XP2 declaration 0x2203660
    static GameCore::Definition::MutuallyExclusiveDistrict * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
