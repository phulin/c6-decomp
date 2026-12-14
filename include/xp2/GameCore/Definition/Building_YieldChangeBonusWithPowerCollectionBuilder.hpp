#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class Building_YieldChangeBonusWithPowerCollectionBuilder {
public:
    // XP2 declaration 0x21ee800
    static GameCore::Definition::Building_YieldChangeBonusWithPower * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21ee8c0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21ee8d0
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
