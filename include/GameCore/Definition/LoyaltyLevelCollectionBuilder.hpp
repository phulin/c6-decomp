#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class LoyaltyLevelCollectionBuilder {
public:
    // XP2 declaration 0x2201a10
    static GameCore::Definition::LoyaltyLevel * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
