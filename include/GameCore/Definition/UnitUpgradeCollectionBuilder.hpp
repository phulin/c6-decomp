#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class UnitUpgradeCollectionBuilder {
public:
    // XP2 declaration 0x221e2b0
    static GameCore::Definition::UnitUpgrade * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
