#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class RandomEvent_PillagedDistrictCollectionBuilder {
public:
    // XP2 declaration 0x2209980
    static GameCore::Definition::RandomEvent_PillagedDistrict * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2209a20
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2209a30
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
