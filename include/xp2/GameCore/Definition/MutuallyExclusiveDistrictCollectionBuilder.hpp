#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class MutuallyExclusiveDistrictCollectionBuilder {
public:
    // XP2 declaration 0x2203660
    static GameCore::Definition::MutuallyExclusiveDistrict * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2203700
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2203710
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
