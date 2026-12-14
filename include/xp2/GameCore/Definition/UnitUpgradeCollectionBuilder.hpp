#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class UnitUpgradeCollectionBuilder {
public:
    // XP2 declaration 0x221e2b0
    static GameCore::Definition::UnitUpgrade * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221e350
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221e360
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
