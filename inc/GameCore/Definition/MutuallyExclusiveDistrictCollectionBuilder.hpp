#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class MutuallyExclusiveDistrict; }

namespace GameCore::Definition {

class MutuallyExclusiveDistrictCollectionBuilder {
public:
    // XP2 declaration 0x2203660
    static GameCore::Definition::MutuallyExclusiveDistrict * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2203700
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2203710
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
