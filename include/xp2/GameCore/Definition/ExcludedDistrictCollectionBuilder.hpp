#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class ExcludedDistrictCollectionBuilder {
public:
    // XP2 declaration 0x21f8440
    static GameCore::Definition::ExcludedDistrict * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f84e0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f84f0
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
